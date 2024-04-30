#include "GameState.h"

/* ===== CONSTRUCTORS ===== */
GameState::GameState()
  : children (), board ()
{
} //Default

GameState::GameState(const GameState &g)
  : children(), board(g.getBoardCopy())
{
} //Copy

GameState::~GameState() {
} //Destructor

/* ===== BOARD STATE ===== */
Board& GameState::getBoard() {
  return board;
} //getBoard

void GameState::setBoard(Board b) {
  board = b;
} //setBoard

Board GameState::getBoardCopy() const {
  return Board(board.getFen());
} //getBoard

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

/* ===== TREE VARIABLES ===== */
int GameState::getNumChildren() const {
  return children.size();
}

/* ===== INTERACTION ===== */
void GameState::addChild(MoveNode m) {
  children.push_back(m);
} //move

void GameState::makeMove(Move m) {
  board.makeMove(m);
} //makeMove

void GameState::unmakeMove(Move m) {
  board.unmakeMove(m);
} //makeMove
