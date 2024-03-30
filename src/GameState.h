#ifndef GAMESTATE_H
#define GAMESTATE_H

#include <stdint.h>
#include <vector>
#include "chess-library-master/include/chess.hpp"

using namespace chess;

class GameState {
 public:
  /* ===== CONSTRUCTORS ===== */
  GameState();
  GameState(const GameState &g);

  /* ===== BOARD STATE ===== */
  Board getBoard();
  std::vector<std::vector<char>> getBoardArray();
  void setBoardArray();
  Bitboard getBitBoard();
  uint64_t getBoardHash();
  
  /* ===== STATE VARIABLES ===== */
  enum Player { WHITE, BLACK };
  Player getCurrPlayer();
  
  /* ===== TREE STATE ===== */
  GameState * getParent();
  std::vector<GameState> getChildren();

  /* ===== INTERACTION ===== */
  void move(Move m);
  
private:
  /* ===== BOARD VARIABLES ===== */
  Board board;
  std::vector<std::vector<char>> boardArray;

  /* ===== TREE VARIABLES ===== */
  GameState * parent;
  std::vector<GameState> children;
}; //Class

#endif

