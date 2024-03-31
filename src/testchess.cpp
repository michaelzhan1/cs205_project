#include "GameState.h"
#include "ChessEngine.h"

using namespace chess;

int main () {
    
    // GameState g;

    // Movelist moves;
    // movegen::legalmoves(moves, g.getBoard());

    // std::cout << g.getBoard() << std::endl;

    // for (auto& move : moves) {
    //     g.addChild(move);
    //     std::cout << g.children.at(g.children.size() - 1).getBoard() << std::endl;
    // }
    ChessEngine c(0);
    std::cout << c.getState().getBoardCopy() << std::endl;
    
    c.compChildren();
    std::cout << c.getState().children.size() << "\n";
    for (auto& child : c.getState().children) {
      std::cout << child.getBoard();
    }
    
    return 0;
}
