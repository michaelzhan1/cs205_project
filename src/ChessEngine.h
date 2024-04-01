#include "GameState.h"

class ChessEngine
{
private:
  int player_;
  int depth_;
  GameState state_;
  // other metaparams?

public:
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
  double scorePosition(GameState game); // score the position of the game
  double evalState(GameState &gs, int currDepth); // run the actual minimax algorithm
  double evalStateAlphaBeta(GameState &gs, int currDepth, double alpha, double beta); // alpha-beta pruning evaluation of game tree
};

