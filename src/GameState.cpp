#include "GameState.h"

/* ===== CONSTRUCTORS ===== */
GameState::GameState() : _board() {}
GameState::GameState(const GameState &g) : _board(g.getBoardCopy()) {}
GameState::~GameState() {}

/* ===== BOARD STATE ===== */
Board& GameState::getBoard() {return _board;}
Board GameState::getBoardCopy() const {return Board(_board.getFen());}
void GameState::setBoard(Board b) {_board = b;}

bool GameState::isGameOver() const {
  return _board.isGameOver().second != GameResult::NONE;
} //isGameOver

GameState::Player GameState::getCurrPlayer() const {
  return int(_board.sideToMove()) == 0 ? GameState::Player::WHITE
                                      : GameState::Player::BLACK;
} //getCurrPlayer

/* ===== INTERACTION ===== */
void GameState::makeMove(Move m) {_board.makeMove(m);}
void GameState::unmakeMove(Move m) {_board.unmakeMove(m);}
