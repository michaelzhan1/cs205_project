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
    s.setBoard(Board("8/2R4p/5pk1/1P4p1/3Pr3/R3B2P/1P6/1K6 b - - 0 1"));

    Move move;

    // make repetition moves
    move = uci::parseSan(s.getBoard(), "Rh4");
    s.getBoard().makeMove(move);
    move = uci::parseSan(s.getBoard(), "Bf2");
    s.getBoard().makeMove(move);
    move = uci::parseSan(s.getBoard(), "Rf4");
    s.getBoard().makeMove(move);
    move = uci::parseSan(s.getBoard(), "Be3");
    s.getBoard().makeMove(move);

    move = uci::parseSan(s.getBoard(), "Rh4");
    s.getBoard().makeMove(move);
    move = uci::parseSan(s.getBoard(), "Bf2");
    s.getBoard().makeMove(move);
    move = uci::parseSan(s.getBoard(), "Rf4");
    s.getBoard().makeMove(move);

    // move = uci::parseSan(s.getBoard(), "Be3");
    // s.getBoard().makeMove(move);
    // move = uci::parseSan(s.getBoard(), "Rh4");
    // s.getBoard().makeMove(move);

    c.evalState(s, 3);
    std::cout << s.getBoard() << "\n";
    std::cout << s.getPrevMoveSan() << "\n";
    
    return 0;
}
