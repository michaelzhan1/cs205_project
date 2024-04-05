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
  setPrevMoveSan(g.getPrevMoveSan());
} //Copy

GameState::~GameState() {
  for (GameState* g : children) {
    delete g;
  } //for
} //Destructor

/* ===== BOARD STATE ===== */
Board& GameState::getBoard() {
  return board;
} //getBoard

void GameState::setBoard(Board b) {
  board = b;
  setBoardArray();
} //setBoard

Board GameState::getBoardCopy() const {
  return Board(board.getFen());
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

std::string GameState::getPrevMoveSan() const {
  return prevMoveSan;
} //getPrevMove

void GameState::setPrevMoveSan(std::string move) {
  prevMoveSan = move;
} //setPrevMove

/* ===== INTERACTION ===== */
void GameState::addChild(Move m) {
  GameState* next = new GameState(*this);
  next->prevMoveSan = uci::moveToSan(next->getBoard(), m);
  next->getBoard().makeMove(m);
  next->parent = this;
  children.push_back(next);
} //move
