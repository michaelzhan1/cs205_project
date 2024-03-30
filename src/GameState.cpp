#include "GameState.h"

/* ===== CONSTRUCTORS ===== */
// GameState::GameState() {
//   //board representations
//   board = {
//         {'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'},
//         {'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'},
//         {'.', '.', '.', '.', '.', '.', '.', '.'},
//         {'.', '.', '.', '.', '.', '.', '.', '.'},
//         {'.', '.', '.', '.', '.', '.', '.', '.'},
//         {'.', '.', '.', '.', '.', '.', '.', '.'},
//         {'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
//         {'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'}
//     };
//   boardHash = getBoardHash();
  
//   //state variables
//   currPlayer = 0; //white
//   gameOver = false;
//   whiteInCheck = false;
//   blackInCheck = false;
//   whiteScore = -1;
//   blackScore = -1;

//   //tree variables
//   parent = nullptr;
// } //Default

// GameState::GameState(const GameState &g) {
// } //Copy

//   //* ===== BOARD STATE ===== */
// std::vector<std::vector<char>> GameState::getBoard() { return board; }//getBoard
// void GameState::setBoard(std::vector<std::vector<char>> b) { board = b; }

// void GameState::bb2board() {
  
// } //bb2board

// void GameState::board2bb() {
//   for (int i = 0; i < 8; i++) {
//     for (int j = 0; j < 8; j++) {
//       if (board[i][j] == '.') continue;

//       uint64_t mask = 1ULL << (8 * i + j);
//       switch (board[i][j]) {
//       case 'r':
//         bb_br |= mask;
//         break;
//       case 'n':
//         bb_bn |= mask;
//         break;
//       case 'b':
//         bb_bb |= mask;
//         break;
//       case 'q':
//         bb_bq |= mask;
//         break;
//       case 'k':
//         bb_bk |= mask;
//         break;
//       case 'p':
//         bb_bp |= mask;
//         break;
//       case 'R':
//         bb_wr |= mask;
//         break;
//       case 'N':
//         bb_wn |= mask;
//         break;
//       case 'B':
//         bb_wb |= mask;
//         break;
//       case 'Q':
//         bb_wq |= mask;
//         break;
//       case 'K':
//         bb_wk |= mask;
//         break;
//       case 'P':
//         bb_wp |= mask;
//         break;
//       } //switch
//     } //for
//   } //for
  
// } //board2bb

// uint64_t GameState::getBoardHash() {
//   return 0;
// } //getBoardHash
  
// int GameState::getCurrPlayer() { return currPlayer; }
// void GameState::setCurrPlayer(int p) { currPlayer = p; }
  
// bool GameState::getGameOver() { return gameOver; }
// void GameState::setGameOver() { gameOver = true; }

// bool GameState::getWhiteInCheck() { return whiteInCheck; }
// void GameState::setWhiteInCheck(bool inCheck) { whiteInCheck = inCheck; }

// bool GameState::getBlackInCheck() { return blackInCheck; }
// void GameState::setBlackInCheck(bool inCheck) { blackInCheck = inCheck; }
  
// double GameState::getWhiteScore() { return whiteScore; }
// void GameState::setWhiteScore(double score) { whiteScore = score;}

// double GameState::getBlackScore() { return blackScore; }
// void GameState::setBlackScore(double score) { blackScore = score;}

// void GameState::makeMove(int xStart, int yStart, int xEnd, int yEnd) {
  
// } //makeMove

/* ===== CONSTRUCTORS ===== */
GameState::GameState() {}
GameState::GameState(const GameState &g) {}

/* ===== BOARD STATE ===== */
Board GameState::getBoard() { return board; }
std::vector<std::vector<char>> GameState::getBoardArray() {
    //FILL
    std::vector<std::vector<char>>c;
    Bitboard bb = board.occ();
    return c;

};
int GameState::getCurrPlayer() { return currPlayer; }
void GameState::setCurrPlayer(int p) { currPlayer = p; };

//   /* ===== TREE STATE ===== */
GameState * GameState::getParent() { return parent; }
GameState GameState::setParent(GameState p) { return p; }

std::vector<GameState> GameState::getChildren() { return children; }
void GameState::setChildren(std::vector <GameState> c) { children = c; }


