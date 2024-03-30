#include "GameState.h"

/* ===== CONSTRUCTORS ===== */
GameState::GameState() {
  //TODO
} //Default
GameState::GameState(const GameState &g) {
  //TODO
} //Copy

/* ===== BOARD STATE ===== */
Board GameState::getBoard() {
  return board;
} //getBoard

void GameState::setBoardArray() {

  for (int i = 0; i < 64; i++) {
    boardArray[i/8][i%8] = std::string(board.at(i)).at(0);
  }

  return;
} //setBoardArray

std::vector<std::vector<char>> GameState::getBoardArray() { return boardArray; }

void GameState::setBoardArray() {

  std::vector<std::vector<char>> boardArray (8,std::vector<char>(8));

  for (int i = 0; i < 64; i++) {
    boardArray[i/8][i%8] = std::string(board.at(i)).at(0);
  }

  return;
} //setBoardArray

Bitboard GameState::getBitBoard() {
  return board.occ();
} //getBitBoard

uint64_t GameState::getBoardHash() {
  return board.hash();
} //getBoardHash

GameState::Player GameState::getCurrPlayer() {
  return int(board.sideToMove()) == 0 ? GameState::Player::WHITE
    : GameState::Player::BLACK;
} //getCurrPlayer

/* ===== TREE STATE ===== */
GameState * GameState::getParent() {
  return parent;
} //getParent

std::vector<GameState> GameState::getChildren() {
  return children;
} //getChildren

/* ===== INTERACTION ===== */
void move(Move m) {
  //TODO
} //move
