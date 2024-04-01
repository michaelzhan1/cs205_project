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

  /* ===== BOARD VARIABLES ===== */
  enum Player { WHITE, BLACK };

  /* ===== BOARD STATE ===== */
  Board& getBoard();
  Board getBoardCopy() const;
  std::vector<std::vector<char>> getBoardArray() const;
  Bitboard getBitBoard() const;
  uint64_t getBoardHash() const;
  bool isGameOver() const;
  Player getCurrPlayer() const;
  Move getPrevMove() const;
  
  /* ===== TREE VARIABLES ===== */
  GameState * parent;
  std::vector<GameState> children;

  /* ===== INTERACTION ===== */
  void addChild(Move m);
  
private:
  /* ===== BOARD ===== */
  Board board;
  std::vector<std::vector<char>> boardArray;
  Move prevMove;
  void setBoardArray();
}; //Class

#endif

