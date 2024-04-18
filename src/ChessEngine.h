#include "GameState.h"

class ChessEngine
{
private:
  int player_;
  int depth_;
  GameState state_;
  // other metaparams?
    //piece values
  const int MIN_EVAL = -100000, MAX_EVAL = 100000;

  const int
    pVal = 100,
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
  
public:
  #ifdef ANALYSIS
  // define public access variables for analysis
  double totalNodes = 0;
  double baseChildCount = 0;
  #endif

  // Constructor
  ChessEngine(int depth);

  // Destructor
  ~ChessEngine();

  // Getters and Setters
  int getDepth();
  void setDepth(int depth);
  GameState& getState();
  void setState(GameState state);

  // Methods
  void compChildren(GameState& game); // set children attribute in GameState instance
  double scorePosition(GameState& game); // score the position of the game
  void buildTree(GameState& gs, MoveNode& mn, int currDepth, int maxDepth);
  double scoreTree(GameState& gs, MoveNode &mn, int depth);
  double scoreTreeAlphaBeta(GameState& gs, MoveNode &mn, int depth, double alpha, double beta);
  void playBestMove(GameState& gs, int depth, bool useAlphaBeta);
  double evalState(GameState &gs, int currDepth); // run the actual minimax algorithm
  double evalStateAlphaBeta(GameState &gs, int currDepth, double alpha, double beta); // alpha-beta pruning evaluation of game tree
};

