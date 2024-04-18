#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <float.h>
#include "GameState.h"
#include "ChessEngine.h"
#include <chrono>
#ifdef ANALYSIS
#include "papi.h"
#endif


const bool DEBUG = false;

class Runner {
  ChessEngine engine_;
  GameState state_;

public:
  Runner (ChessEngine& engine) : engine_(engine), state_() {
  } //Constructor

  ~Runner() {
  } //Destructor
    
  void run() {
    std::cout << "[White \"Engine1\"]\n";
    std::cout << "[Black \"Engine2\"]\n";
    std::cout << "\n";

    if (DEBUG) std::cout << state_.getBoard() << "\n";
    while (!state_.isGameOver()) {
      engine_.playBestMove(state_, engine_.getDepth(), false);
      //engine_.evalState(state_,engine_.getDepth());
      if (DEBUG) std::cout << state_.getBoard() << "\n";      
    } //while

    if (state_.getBoard().isGameOver().second == GameResult::DRAW) {
      std::cout << "1/2-1/2\n";
    } else if (state_.getBoard().isGameOver().second == GameResult::LOSE && state_.getCurrPlayer() == GameState::Player::WHITE) {
      std::cout << "0-1\n";
    } else {
      std::cout << "1-0\n";
    } //if
  } //run

  void runAlphaBeta() {
    std::cout << "[White \"Engine1\"]\n";
    std::cout << "[Black \"Engine2\"]\n";
    std::cout << "\n";
    
    #ifdef ANALYSIS
    std::ofstream nodeCountOutput("output/ab_nodes_depth" + std::to_string(engine_.getDepth()) + "_T1" + ".txt");
    nodeCountOutput << "Player,nNodes,AvgChildrenPerNode,nBases" << std::endl;
    #endif

    if (DEBUG) std::cout << state_.getBoard() << "\n";
    while (!state_.isGameOver()) {
      // engine_.evalStateAlphaBeta(state_, engine_.getDepth(), -DBL_MAX, DBL_MAX);
      engine_.playBestMove(state_, engine_.getDepth(), true);
      
      #ifdef ANALYSIS
      // output info to file
      nodeCountOutput << state_.getCurrPlayer() << "," << engine_.totalNodes << "," << engine_.totalNodes/(engine_.totalNodes - engine_.baseChildCount) << "," << engine_.baseChildCount << std::endl;
      // reset variables
      engine_.totalNodes = 0;
      engine_.baseChildCount = 0;
      #endif 

      if (DEBUG) std::cout << state_.getBoard() << "\n";
    } //while

    if (state_.getBoard().isGameOver().second == GameResult::DRAW) {
      std::cout << "1/2-1/2\n";
    } else if (state_.getBoard().isGameOver().second == GameResult::LOSE && state_.getCurrPlayer() == GameState::Player::WHITE) {
      std::cout << "0-1\n";
    } else {
      std::cout << "1-0\n";
    } //if
  } //runAlphaBeta
};


int main (int argc, char* argv[]) {


  #ifdef ANALYSIS
    auto start = std::chrono::steady_clock::now();
    int event_set = PAPI_NULL;
    int events[1] = {PAPI_LST_INS};
    long long int counters[1];

    PAPI_library_init(PAPI_VER_CURRENT);
    PAPI_create_eventset(&event_set);
    PAPI_add_events(event_set, events, 1);
    PAPI_start(event_set);
  #endif


  int depth = std::stoi(argv[1]);

  if (argc == 3 && argv[2] == std::string("ab")) {
    ChessEngine engine = ChessEngine(depth);
    Runner runner = Runner(engine);
    runner.runAlphaBeta();
  } else {
    ChessEngine engine = ChessEngine(depth);
    Runner runner = Runner(engine);
    runner.run();
  }


  #ifdef ANALYSIS
    auto end = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    std::cout << "Time taken: " << duration << " milliseconds" << std::endl;
    PAPI_stop(event_set, counters);
    const long long total_load_stores = counters[0];
    std::string outputFileName = "output/ab_papi_depth" + std::to_string(depth) + "_T1" + ".txt";
    std::ofstream outputFile(outputFileName);
    outputFile << "Memory Load and Stores" << std::endl;
    outputFile << total_load_stores << std::endl;
    outputFile.close();
  #endif
  return 0;
};
