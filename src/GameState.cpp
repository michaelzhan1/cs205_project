#include "GameState.h"

/* ===== CONSTRUCTORS ===== */
GameState::GameState()
  : parent (nullptr), children (), board (), boardArray(8, std::vector<char> (8))
{
  setBoardArray();
} //Default

GameState::GameState(const GameState &g)
  : parent (nullptr), children(), board(g.getBoardCopy()), boardArray(8, std::vector<char> (8))
{
  setBoardArray();  
} //Copy

/* ===== BOARD STATE ===== */
Board& GameState::getBoard() {
  return board;
} //getBoard

Board GameState::getBoardCopy() const {
  return board;
} //getBoard

void GameState::setBoardArray() {
  for (int i = 0; i < 64; i++) {
    boardArray[i/8][i%8] = std::string(board.at(i)).at(0);
  } //for
} //setBoardArray

std::vector<std::vector<char>> GameState::getBoardArray() const {
  return boardArray;
} //getBoardArray

Bitboard GameState::getBitBoard() const {
  return board.occ();
} //getBitBoard

uint64_t GameState::getBoardHash() const {
  return board.hash();
} //getBoardHash

bool GameState::isGameOver() const {
  return board.isGameOver().second != GameResult::NONE;
} //isGameOver

GameState::Player GameState::getCurrPlayer() const {
  return int(board.sideToMove()) == 0 ? GameState::Player::WHITE
    : GameState::Player::BLACK;
} //getCurrPlayer

Move GameState::getPrevMove() const {
  return prevMove;
} //getPrevMove

/* ===== INTERACTION ===== */
void GameState::addChild(Move m) {
  GameState next(*this);
  next.getBoard().makeMove(m);
  next.parent = this;
  next.prevMove = m;
  children.push_back(next);
} //move
