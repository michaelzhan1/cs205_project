#ifndef GAMESTATE
#define GAMESTATE

#include <stdint.h>
#include <vector>
#include "GameState.h"

class GameState {
 public:
  //Constructors
  GameState();
  GameState(const GameState &g);

  //Board
  char ** getBoard();
  void setBoard(char ** b) { board = b; }
  uint64_t getBoardHash();
  
  int getCurrPlayer() { return currPlayer; }
  void setCurrPlayer(int p) { currPlayer = p; }
  
  bool getGameOver() { return gameOver; }
  void setGameOver() { gameOver = true; }

  bool getWhiteInCheck() { return whiteInCheck; }
  void setWhiteInCheck(bool inCheck) { whiteInCheck = inCheck; }

  bool getBlackInCheck() { return blackInCheck; }
  void setBlackInCheck(bool inCheck) { blackInCheck = inCheck; }
  
  double getWhiteScore() { return whiteScore; }
  void setWhiteScore(double score) { whiteScore = score;}

  double getBlackScore() { return blackScore; }
  void setBlackScore(double score) { blackScore = score;}

  void makeMove(int xStart, int yStart, int xEnd, int yEnd);

  //Tree
  GameState * getParent() { return parent; }
  GameState setParent(GameState p) { return p; }

  std::vector<GameState> getChildren() { return children; }
  void setChildren(std::vector <GameState> c) { children = c; }

 private:
  //Board representations
  char ** board;
  uint64_t bb_bp, bb_br, bb_bn, bb_bb, bb_bk, bb_bq;
  uint64_t bb_wp, bb_wr, bb_wn, bb_wb, bb_wk, bb_wq;
  uint64_t boardHash;
  void bb2board();
  void board2bb();
  
  //State variables
  int currPlayer = 0; // White = 0
  bool gameOver = false;
  bool whiteInCheck;
  bool blackInCheck;
  double whiteScore;
  double blackScore;

  //Tree requirements
  GameState * parent;
  std::vector<GameState> children;
}; //Class

#endif
