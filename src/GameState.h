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
  Board& getBoard();
  Board getBoardCopy() const;
  void setBoardArray();
  std::vector<std::vector<char>> getBoardArray() const;
  Bitboard getBitBoard() const;
  uint64_t getBoardHash() const;
  
  /* ===== STATE VARIABLES ===== */
  enum Player { WHITE, BLACK };
  Player getCurrPlayer() const;

  /* ===== TREE VARIABLES ===== */
  GameState * parent;
  std::vector<GameState> children;

  /* ===== INTERACTION ===== */
  void addChild(Move m);
  
private:
  /* ===== BOARD VARIABLES ===== */
  Board board;
  std::vector<std::vector<char>> boardArray;
}; //Class

#endif

