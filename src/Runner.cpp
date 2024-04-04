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
    int turn = 1;

    std::ofstream fh;
    fh.open("output.pgn");
    fh << "[White \"Engine1\"]\n";
    fh << "[Black \"Engine2\"]\n";
    fh << "\n";

    if (DEBUG) std::cout << state_.getBoard() << "\n";
    while (!state_.isGameOver()) {
      engine_.evalState(state_,engine_.getDepth());
      if (DEBUG) std::cout << state_.getBoard() << "\n";
      std::cout << state_.getPrevMoveSan() << "\n";

      if (state_.getCurrPlayer() == GameState::Player::BLACK) {
        fh << turn << ". " << state_.getPrevMoveSan() << " ";
      } else {
        fh << state_.getPrevMoveSan() << " ";
        turn++;
      }
    } //while

    if (state_.getBoard().isGameOver().second == GameResult::DRAW) {
      fh << "1/2-1/2\n";
    } else if (state_.getBoard().isGameOver().second == GameResult::LOSE && state_.getCurrPlayer() == GameState::Player::WHITE) {
      fh << "0-1\n";
    } else {
      fh << "1-0\n";
    }

    fh.close();
  } //run

  void runAlphaBeta() {
    int turn = 1;

    std::ofstream fh;
    fh.open("output.pgn");
    fh << "[White \"Engine1\"]\n";
    fh << "[Black \"Engine2\"]\n";
    fh << "\n";

    if (DEBUG) std::cout << state_.getBoard() << "\n";
    while (!state_.isGameOver()) {
      engine_.evalStateAlphaBeta(state_, engine_.getDepth(), -DBL_MAX, DBL_MAX);
      if (DEBUG) std::cout << state_.getBoard() << "\n";
      std::cout << state_.getPrevMoveSan() << "\n";

      if (state_.getCurrPlayer() == GameState::Player::BLACK) {
        fh << turn << ". " << state_.getPrevMoveSan() << " ";
      } else {
        fh << state_.getPrevMoveSan() << " ";
        turn++;
      }
    } //while

    if (state_.getBoard().isGameOver().second == GameResult::DRAW) {
      fh << "1/2-1/2\n";
    } else if (state_.getBoard().isGameOver().second == GameResult::LOSE && state_.getCurrPlayer() == GameState::Player::WHITE) {
      fh << "0-1\n";
    } else {
      fh << "1-0\n";
    }

    fh.close();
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
