#include <iostream>
#include "GameState.h"
#include "ChessEngine.h"

class Runner {
  // ChessEngine engines[2] = {ChessEngine(0), ChessEngine(1)};
  ChessEngine engine_;
  GameState state_;

public:
  // Runner(ChessEngine engine1, ChessEngine engine2) : engines {engine1, engine2}, state() {
   
  // }

  Runner (ChessEngine& engine) : engine_(engine), state_() {}

  // Destructor
  ~Runner() {

  }
    
  void run() {
    std::cout << state_.getBoard() << "\n";
    while (!state_.isGameOver()) {
      engine_.evalState(state_,engine_.getDepth());
      std::cout << state_.getBoard() << "\n";
      std::cout << state_.getPrevMoveSan() << "\n";
    } //while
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
  Runner runner = Runner(engine);
  runner.run();
  return 0;
};
