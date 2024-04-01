#include "GameState.h"
#include "ChessEngine.h"

using namespace chess;

int main (int argc, char* argv[]) {
    
    // int depth = std::stoi(argv[1]);

    // ChessEngine c = ChessEngine(depth);
    // GameState s = GameState();
    // while (!s.isGameOver()) {
    //   c.evalState(s,depth);
    //   // if (s.getBoard().hash)
    //   std::cout << s.getBoard();
    // }

    ChessEngine c = ChessEngine(3);
    GameState s = GameState();
    s.setBoard(Board("8/3R4/8/8/R7/7P/4k1K1/B7 w - - 0 1"));

    c.evalState(s,3);
    std::cout << s.getBoard() << std::endl;
    std::cout << "Move made: " << s.getPrevMoveSan() << "\n";
    
    return 0;
}
