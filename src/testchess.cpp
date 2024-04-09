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
    s.setBoard(Board("1k6/5p2/8/5P2/6K1/8/2r5/5q1q b - - 0 1"));

    c.evalStateAlphaBeta(s, 3, -100000000, 100000000);
    // c.evalState(s, 3);
    std::cout << s.getBoard() << std::endl;

    
    
    return 0;
}
