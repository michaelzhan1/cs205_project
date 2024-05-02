#ifndef GAMESTATE_H
#define GAMESTATE_H

#include <stdint.h>
#include <vector>
#include <string>
#include "MoveNode.h"
#include "chess-library-master/include/chess.hpp"

using namespace chess;

/**
 * Class GameState
 * Represents the state of the chess game
*/
class GameState {
  public:
    /* ===== BOARD VARIABLES ===== */
    enum Player { WHITE, BLACK }; // Enum describing the possible players
    /* ===== END BOARD VARIABLES ===== */


    /* ===== CONSTRUCTORS ===== */
    /**
     * Default constructor
     * @return a GameState object
    */
    GameState();

    /**
     * Copy constructor
     * @param g a GameState object
     * @return a copy of the GameState object
    */
    GameState(const GameState &g);

    /**
     * Destructor
    */
    ~GameState();
    /* ===== END CONSTRUCTORS ===== */


    /* ===== BOARD STATE ===== */
    /**
     * Board getter
     * @return a reference to the private _board object
    */
    Board& getBoard();

    /**
     * Board copier
     * @return a copy of the private _board object
    */
    Board getBoardCopy() const;

    /**
     * Board setter
     * @param b a Board object
    */
    void setBoard(Board b);

    /**
     * Check if the game is over
     * @return true if the game is over, false otherwise
    */
    bool isGameOver() const;

    /**
     * Get the current player
     * @return an enum of the current player
    */
    Player getCurrPlayer() const;
    /* ===== END BOARD STATE ===== */


    /* ===== INTERACTION ===== */
    /**
     * Make a move on the board
     * @param m a Move object
    */
    void makeMove(Move m);

    /**
     * Undo a move on the board
     * @param m a Move object
    */
    void unmakeMove(Move m);
    /* ===== END INTERACTION ===== */


  private:
    /* ===== PRIVATE ATTRIBUTES ===== */
    char pad;       // dummy variable. won't run without this, even if it's not used
    Board _board;   // the current board state
    /* ===== END PRIVATE ATTRIBUTES ===== */

}; //Class GameState

#endif

