#ifndef GAMESTATE_H
#define GAMESTATE_H

#include <stdint.h>
#include <vector>
#include <string>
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
  void setBoard(Board b);
  Board getBoardCopy() const;
  std::vector<std::vector<char>> getBoardArray() const;
  Bitboard getBitBoard() const;
  uint64_t getBoardHash() const;
  bool isGameOver() const;
  Player getCurrPlayer() const;
  void setPrevMoveSan(std::string move);
  std::string getPrevMoveSan() const;
  
  /* ===== TREE VARIABLES ===== */
  GameState * parent;
  std::vector<Move> children;

  /* ===== INTERACTION ===== */
  void addChild(Move m);
  void makeMove(Move m);
  void unmakeMove(Move m);
  
private:
  /* ===== BOARD ===== */
  Board board;
  std::vector<std::vector<char>> boardArray;
  std::string prevMoveSan;
  void setBoardArray();
}; //Class

#endif

