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

std::vector<std::vector<char>> GameState::getBoardArray() {
  //TODO
  return std::vector<std::vector<char>> ();
} //getBoardArray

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
