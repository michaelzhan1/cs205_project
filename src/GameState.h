// #ifndef GAMESTATE
// #define GAMESTATE

// #include <stdint.h>
// #include <vector>

// class GameState {
//  public:
//   /* ===== CONSTRUCTORS ===== */
//   GameState();
//   GameState(const GameState &g);

//   /* ===== BOARD STATE ===== */
//   std::vector<std::vector<char>> getBoard();
//   void setBoard(std::vector<std::vector<char>>  b);
//   uint64_t getBoardHash();
  
//   int getCurrPlayer();
//   void setCurrPlayer(int p);
  
//   bool getGameOver();
//   void setGameOver();

//   bool getWhiteInCheck();
//   void setWhiteInCheck(bool inCheck);

//   bool getBlackInCheck();
//   void setBlackInCheck(bool inCheck);
  
//   double getWhiteScore();
//   void setWhiteScore(double score);

//   double getBlackScore();
//   void setBlackScore(double score);

//   void makeMove(int xStart, int yStart, int xEnd, int yEnd);

  // /* ===== TREE STATE ===== */
  // GameState * getParent();
  // GameState setParent(GameState p);

  // std::vector<GameState> getChildren();
  // void setChildren(std::vector <GameState> c);

//  private:
//   /* ===== BOARD REPRESENTATIONS ===== */
//   std::vector<std::vector<char>> board;
//   uint64_t bb_bp, bb_br, bb_bn, bb_bb, bb_bk, bb_bq;
//   uint64_t bb_wp, bb_wr, bb_wn, bb_wb, bb_wk, bb_wq;
//   uint64_t boardHash;
//   void bb2board();
//   void board2bb();
  
//   /* ===== STATE VARIABLES ===== */
//   int currPlayer; // White = 0
//   bool gameOver;
//   bool whiteInCheck;
//   bool blackInCheck;
//   double whiteScore;
//   double blackScore;

//   /* ===== TREE VARIABLES ===== */
//   GameState * parent;
//   std::vector<GameState> children;
// }; //Class

// #endif
#ifndef GAMESTATE
#define GAMESTATE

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
  Board board;
  Board getBoard();
  std::vector<std::vector<char>> getBoardArray();

  /* ===== STATE VARIABLES ===== */
  int currPlayer; // White = 0

  int getCurrPlayer();
  void setCurrPlayer(int p);

//   /* ===== TREE VARIABLES ===== */
  GameState * parent;
  std::vector<GameState> children;

  //   /* ===== TREE STATE ===== */
  GameState * getParent();
  GameState setParent(GameState p);

  std::vector<GameState> getChildren();
  void setChildren(std::vector <GameState> c);

}; //Class

#endif

