#include <iostream>
#include "GameState.h"
#include "ChessEngine.h"

class Runner {
  ChessEngine engines[2] = {ChessEngine(0), ChessEngine(1)};
  GameState state;

public:
  Runner() : state() {
    
  } //Default

  Runner(ChessEngine engine1, ChessEngine engine2) : engines {engine1, engine2}, state() {
   
  }

  // Destructor
  ~Runner() {

  }
    
  void run() {
    while (!state.isGameOver()) {
      state = engines[0].evalState(state);
      std::cout << state.getBoard() << "\n";
      state = engines[1].evalState(state);
      std::cout << state.getBoard() << "\n";
    } //while
  } //run
};


int main (int argc, char* argv[]) {
  if (argc != 3) {
    std::cout << "Usage: ./Runner <engine1 depth> <engine2 depth>" << std::endl;
    return 1;
  }

  int depth1 = std::stoi(argv[1]);
  int depth2 = std::stoi(argv[2]);

  ChessEngine engine1 = ChessEngine(depth1);
  ChessEngine engine2 = ChessEngine(depth2);

  Runner runner = Runner(engine1, engine2);
  runner.run();
  return 0;
};
