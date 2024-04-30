#ifndef GAMESTATE_H
#define GAMESTATE_H

#include <stdint.h>
#include <vector>
#include <string>
#include "MoveNode.h"
#include "chess-library-master/include/chess.hpp"

using namespace chess;

class GameState {
  public:
    /* ===== CONSTRUCTORS ===== */
    GameState();
    GameState(const GameState &g);
    ~GameState();

    /* ===== BOARD VARIABLES ===== */
    enum Player { WHITE, BLACK };

    /* ===== BOARD STATE ===== */
    Board& getBoard();
    Board getBoardCopy() const;
    void setBoard(Board b);

    bool isGameOver() const;
    Player getCurrPlayer() const;

    /* ===== INTERACTION ===== */
    void makeMove(Move m);
    void unmakeMove(Move m);

  private:
    /* ===== BOARD ===== */
    char pad; // won't run without this, even if it's not used
    Board _board;
}; //Class GameState

#endif

