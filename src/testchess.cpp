#include "GameState.h"
#include "ChessEngine.h"

using namespace chess;

int main (int argc, char* argv[]) {
    
    int depth = std::stoi(argv[1]);

    ChessEngine c = ChessEngine(depth);
    GameState s = GameState();
    while (!s.isGameOver()) {
      c.evalState(s,depth);
      // if (s.getBoard().hash)
      std::cout << s.getBoard();
    }
    
    return 0;
}
