#include <mpi.h>
#include <omp.h>
#include "GameState.h"

/**
 * ChessEngine class
 * 
 * This class takes in a GameState object and builds and evaluates a game tree
 * of some depth to determine the best move to make.
*/
class ChessEngine {
  public:
    #ifdef ANALYSIS
      // define public access variables for analysis
      double totalNodes = 0;
      double baseChildCount = 0;
    #endif

    /* ===== CONSTRUCTORS ===== */
    /**
     * Default constructor
     * @param depth the maximum depth of the game tree
     * @param rank the rank of the current process
     * @param size the total number of processes
     * @return a ChessEngine object
    */
    ChessEngine(int depth, int rank, int size);

    /**
     * Destructor
    */
    ~ChessEngine();
    /* ===== END CONSTRUCTORS ===== */


    /* ===== GETTERS/SETTERS ===== */
    /**
     * Depth getter
     * @return the maximum depth of the game tree
    */
    int getDepth();

    /**
     * Depth setter
     * @param maxDepth the maximum depth of the game tree
    */
    void setDepth(int maxDepth);
    /* ===== END GETTERS/SETTERS ===== */


    /* ===== GAME TREE ===== */
    /**
     * Score a current chess position
     * @param game a GameState object with a certain board position
     * @return a double representing the score of the position
    */
    double scorePosition(GameState& game);

    /**
     * Build the game tree under MoveNode mn to _maxDepth
     * @param gs a GameState object with some board position
     * @param mn a MoveNode object to be the root of the tree
    */
    void buildTree(GameState& gs, MoveNode& mn);

    /**
     * Recursive helper to build the game tree
     * @param gs a GameState object
     * @param mn the current root of the subtree
     * @param currDepth the depth of the current node
    */
    void buildTree_(GameState& gs, MoveNode& mn, int currDepth);

    /**
     * Play the best move based on the move tree, in-place on the GameState object
     * @param gs a GameState object with the current board position
     * @param useAlphaBeta a boolean indicating whether to use alpha-beta pruning
    */
    void playBestMove(GameState &gs, bool useAlphaBeta);

    /**
     * Recursively evaluate a game tree
     * @param gs a GameState object with the root board position
     * @param mn the current node in the tree
     * @param depth the depth of the current node within the tree
     * @return a double representing the score of the current node
    */
    double scoreTree(GameState& gs, MoveNode &mn, int depth);

    /**
     * Recursively evaluate a game tree using alpha-beta pruning
     * @param gs a GameState object with the root board position
     * @param mn the current node in the tree
     * @param depth the depth of the current node within the tree
     * @param alpha the alpha value for alpha-beta pruning
     * @param beta the beta value for alpha-beta pruning
     * @return a double representing the score of the current node
    */
    double scoreTreeAlphaBeta(GameState& gs, MoveNode &mn, int depth, double alpha, double beta);
    /* ===== END GAME TREE ===== */


    /* ===== MPI HELPER ===== */
    /**
     * Assign start and end indices of some number of children to a process
     * @param numChildren the number of children to partition
     * @return a pair of integers representing the start and end indices
    */
    std::pair<int,int> getProcessIndices(int numChildren);

    /**
     * Pack a Move object into an array of integers for MPI sending
     * @param move a Move object
     * @return an array of integers representing the Move object
    */
    int* packMove(Move move);

    /**
     * Unpack an array of integers into a Move object
     * @param buf an array of integers representing a Move object
     * @return a Move object
    */
    Move unpackMove(const int buf[]);
    /* ===== END MPI HELPER ===== */


  private:
    /* ===== PRIVATE ATTRIBUTES ===== */
    int _maxDepth;      // maximum depth of the game tree
    int _rank;          // rank of the current process
    int _size;          // total number of processes
    GameState _state;   // current GameState object with current board position
    /* ===== END PRIVATE ATTRIBUTES ===== */


    /* ===== PIECE EVALUATION VALUES ===== */
    /**
     * The minimum and maximum evaluation values, used for checkmate
    */
    const int MIN_EVAL = -100000,
              MAX_EVAL = 100000;

    /**
     * The evaluation values for each piece
    */
    const int pVal = 100,
              nVal = 320,
              bVal = 330,
              rVal = 500,
              qVal = 900;

    /**
     * The positional score tables for each piece
    */
    int PAWN_W_PST[64] = {
      0,  0,  0,  0,  0,  0,  0,  0,
      5, 10, 10,-20,-20, 10, 10,  5,
      5, -5,-10,  0,  0,-10, -5,  5,
      0,  0,  0, 20, 20,  0,  0,  0,
      5,  5, 10, 25, 25, 10,  5,  5,
      10, 10, 20, 30, 30, 20, 10, 10,
      50, 50, 50, 50, 50, 50, 50, 50,
      0,  0,  0,  0,  0,  0,  0,  0
    };

    int KNIGHT_W_PST[64] = {
      -50,-40,-30,-30,-30,-30,-40,-50,
      -40,-20,  0,  5,  5,  0,-20,-40,
      -30,  5, 10, 15, 15, 10,  5,-30,
      -30,  0, 15, 20, 20, 15,  0,-30,
      -30,  5, 15, 20, 20, 15,  5,-30,
      -30,  0, 10, 15, 15, 10,  0,-30,
      -40,-20,  0,  0,  0,  0,-20,-40,
      -50,-40,-30,-30,-30,-30,-40,-50
    };

    int BISHOP_W_PST[64] = {
      -20,-10,-10,-10,-10,-10,-10,-20,
      -10,  5,  0,  0,  0,  0,  5,-10,
      -10, 10, 10, 10, 10, 10, 10,-10,
      -10,  0, 10, 10, 10, 10,  0,-10,
      -10,  5,  5, 10, 10,  5,  5,-10,
      -10,  0,  5, 10, 10,  5,  0,-10,
      -10,  0,  0,  0,  0,  0,  0,-10,
      -20,-10,-10,-10,-10,-10,-10,-20
    };
    
    int ROOK_W_PST[64] = {
      0,  0,  5,  10, 10, 5,  0,  0,
      -5,  0,  0,  0,  0,  0,  0, -5,
      -5,  0,  0,  0,  0,  0,  0, -5,
      -5,  0,  0,  0,  0,  0,  0, -5,
      -5,  0,  0,  0,  0,  0,  0, -5,
      -5,  0,  0,  0,  0,  0,  0, -5,
      5,  10, 10, 10, 10, 10, 10, 5,
      0,  0,  0,  0,  0,  0,  0,  0,
    };
    
    int QUEEN_W_PST[64] = {
      -20,-10,-10, -5, -5,-10,-10,-20
      -10,  0,  5,  0,  0,  0,  0,-10,
      -10,  5,  5,  5,  5,  5,  0,-10,
      0,  0,  5,  5,  5,  5,  0, -5,
      -5,  0,  5,  5,  5,  5,  0, -5,
      -10,  0,  5,  5,  5,  5,  0,-10,
      -10,  0,  0,  0,  0,  0,  0,-10,
      -20,-10,-10, -5, -5,-10,-10,-20,
    };
    
    int KING_W_PST[64] = {
      20,  30,  10,  0,   0,   10,  30,  20,
      20,  20,  0,   0,   0,   0,   20,  20,
      -10, -20, -20, -20, -20, -20, -20, -10,
      -20, -30, -30, -40, -40, -30, -30, -20,
      -30, -40, -40, -50, -50, -40, -40, -30,
      -30, -40, -40, -50, -50, -40, -40, -30,
      -30, -40, -40, -50, -50, -40, -40, -30,
      -30, -40, -40, -50, -50, -40, -40, -30,
    };

    /**
     * Empty positional score tables for black pieces, to be mirror in construction
    */
    int PAWN_B_PST[64];
    int KNIGHT_B_PST[64];
    int BISHOP_B_PST[64];
    int ROOK_B_PST[64];
    int QUEEN_B_PST[64];
    int KING_B_PST[64];
    /* ===== END PIECE EVALUATION VALUES ===== */

}; //Class ChessEngine
