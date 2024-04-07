#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <float.h>
#include "GameState.h"
#include "ChessEngine.h"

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
      engine_.evalState(state_,engine_.getDepth());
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
    int turn = 1;

    std::cout << "[White \"Engine1\"]\n";
    std::cout << "[Black \"Engine2\"]\n";
    std::cout << "\n";

    if (DEBUG) std::cout << state_.getBoard() << "\n";
    while (!state_.isGameOver()) {
      engine_.evalStateAlphaBeta(state_, engine_.getDepth(), -DBL_MAX, DBL_MAX);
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
  return 0;
};
