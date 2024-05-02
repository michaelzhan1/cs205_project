#include "GameState.h"

/* ===== CONSTRUCTORS ===== */
/**
 * Default constructor
 * @return a GameState object
*/
GameState::GameState() : _board() {}

/**
 * Copy constructor
 * @param g a GameState object
 * @return a copy of the GameState object
*/
GameState::GameState(const GameState &g) : _board(g.getBoardCopy()) {}

/**
 * Destructor
*/
GameState::~GameState() {}
/* ===== END CONSTRUCTORS ===== */


/* ===== BOARD STATE ===== */
/**
 * Board getter
 * @return a reference to the private _board object
*/
Board& GameState::getBoard() {return _board;}

/**
 * Board copier
 * @return a copy of the private _board object
*/
Board GameState::getBoardCopy() const {return Board(_board.getFen());}

/**
 * Board setter
 * @param b a Board object
*/
void GameState::setBoard(Board b) {_board = b;}

/**
 * Check if the game is over
 * 
 * This is a wrapper for the isGameOver function from the chess library.
 * 
 * @return true if the game is over, false otherwise
*/
bool GameState::isGameOver() const {
  return _board.isGameOver().second != GameResult::NONE;
} //isGameOver

/**
 * Get the current player
 * 
 * This is a wrapper for the sideToMove function from the chess library.
 * 
 * @return an Enum representing the current player
*/
GameState::Player GameState::getCurrPlayer() const {
  return int(_board.sideToMove()) == 0 ? GameState::Player::WHITE
                                      : GameState::Player::BLACK;
} //getCurrPlayer
/* ===== END BOARD STATE ===== */


/* ===== INTERACTION ===== */
/**
 * Make a move on the board
 * 
 * This function is a wrapper for the Board::makeMove function
 * from the chess library.
 * 
 * @param m a Move object
*/
void GameState::makeMove(Move m) {_board.makeMove(m);}

/**
 * Undo a move on the board
 * 
 * This function is a wrapper for the Board::unmakeMove function
 * from the chess library.
 * 
 * @param m a Move object
*/
void GameState::unmakeMove(Move m) {_board.unmakeMove(m);}
