#include <mpi.h>
#include <omp.h>
#include "GameState.h"

class ChessEngine {
  public:
    #ifdef ANALYSIS
      // define public access variables for analysis
      double totalNodes = 0;
      double baseChildCount = 0;
    #endif

    /* ===== CONSTRUCTORS ===== */
    ChessEngine(int depth, int rank, int size);
    ~ChessEngine();

    /* ===== GETTERS/SETTERS ===== */
    int getDepth();
    void setDepth(int maxDepth);

    /* ===== GAME TREE ===== */
    double scorePosition(GameState& game);
    void buildTree_(GameState& gs, MoveNode& mn, int currDepth);
    void buildTree(GameState& gs, MoveNode& mn, int currDepth);
    double scoreTree(GameState& gs, MoveNode &mn, int depth);
    double scoreTreeAlphaBeta(GameState& gs, MoveNode &mn, int depth, double alpha, double beta);
    void playBestMove(GameState &gs, bool useAlphaBeta);
    std::pair<int,int> getProcessIndices(int numChildren);
    int* packMove(Move move);
    Move unpackMove(const int buf[]);

  private:
    int _maxDepth;
    int _rank;
    int _size;
    GameState _state;
    
    const int MIN_EVAL = -100000,
              MAX_EVAL = 100000;

    //piece values
    const int pVal = 100,
              nVal = 320,
              bVal = 330,
              rVal = 500,
              qVal = 900;

    //pos values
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

    int PAWN_B_PST[64];
    int KNIGHT_B_PST[64];
    int BISHOP_B_PST[64];
    int ROOK_B_PST[64];
    int QUEEN_B_PST[64];
    int KING_B_PST[64];
}; //Class ChessEngine
