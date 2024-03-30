#include "chess-library-master/include/chess.hpp"

using namespace chess;

int main () {
    Board board = Board("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1");

    Movelist moves;
    movegen::legalmoves(moves, board);

    for (const auto &move : moves) {
        std::cout << uci::moveToUci(move) << std::endl;
    }
    Bitboard bb = board.occ();
    std:: cout << bb;
    // std::cout<< bb.getBits();
    

    return 0;
}