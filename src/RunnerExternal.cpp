#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include "GameState.h"
#include "ChessEngine.h"
#include "ExternalPlayer.h"

class RunnerExternal {
  // ChessEngine engines[2] = {ChessEngine(0), ChessEngine(1)};
  ChessEngine engine_;
  ExternalPlayer external_;
  GameState state_;

public:
  // Runner(ChessEngine engine1, ChessEngine engine2) : engines {engine1, engine2}, state() {
   
  // }

  RunnerExternal (ChessEngine& engine, ExternalPlayer& external) : engine_(engine), external_(external), state_() {}

  // Destructor
  ~RunnerExternal() {

  }
    
  void run() {
    int turn = 1;
    bool engineTurn = true;

    std::ofstream fh;
    fh.open("output.pgn");
    fh << "[White \"Engine1\"]\n";
    fh << "[Black \"Engine2\"]\n";
    fh << "\n";

    std::cout << state_.getBoard() << "\n";
    while (!state_.isGameOver()) {
      if (engineTurn) {
        engine_.evalState(state_,engine_.getDepth());
        std::cout << state_.getBoard() << "\n";
        std::cout << "Engine played: " << state_.getPrevMoveSan() << "\n";
      } else {
        state_ = external_.makeMove(state_);
        std::cout << state_.getBoard() << "\n";
      }

      if (state_.getCurrPlayer() == GameState::Player::BLACK) {
        fh << turn << ". " << state_.getPrevMoveSan() << " ";
      } else {
        fh << state_.getPrevMoveSan() << " ";
        turn++;
      }

      engineTurn = !engineTurn;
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
};


int main (int argc, char* argv[]) {
  // if (argc != 3) {
  //   std::cout << "Usage: ./Runner <engine1 depth> <engine2 depth>" << std::endl;
  //   return 1;
  // }

  // int depth1 = std::stoi(argv[1]);
  // int depth2 = std::stoi(argv[2]);

  // ChessEngine engine1 = ChessEngine(depth1);
  // ChessEngine engine2 = ChessEngine(depth2);

  // Runner runner = Runner(engine1, engine2);
  // runner.run();

  int depth = std::stoi(argv[1]);

  ChessEngine engine = ChessEngine(depth);
  ExternalPlayer external = ExternalPlayer();
  RunnerExternal runner = RunnerExternal(engine, external);
  runner.run();
  return 0;
};
