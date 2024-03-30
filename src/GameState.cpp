#include "GameState.h"

/* ===== CONSTRUCTORS ===== */
/*
GameState::GameState() {
  parent = nullptr;
  children = {};
  board();
} //Default
*/
GameState::GameState()
  : parent (nullptr), children (), board ()
{

} //Default

GameState::GameState(const GameState &g)
  : parent (nullptr), children(), board(g.getBoard())
{
  
} //Copy

/* ===== BOARD STATE ===== */
Board GameState::getBoard() const {
  return board;
} //getBoard

std::vector<std::vector<char>> GameState::getBoardArray() const {
  //TODO
  return std::vector<std::vector<char>> ();
} //getBoardArray

Bitboard GameState::getBitBoard() const {
  return board.occ();
} //getBitBoard

uint64_t GameState::getBoardHash() const {
  return board.hash();
} //getBoardHash

GameState::Player GameState::getCurrPlayer() const {
  return int(board.sideToMove()) == 0 ? GameState::Player::WHITE
    : GameState::Player::BLACK;
} //getCurrPlayer

/* ===== INTERACTION ===== */
void GameState::addChild(Move m) {
  GameState next(*this);
  next.getBoard().makeMove(m);
  next.parent = this;
  children.push_back(next);
} //move
