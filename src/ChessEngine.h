#include "GameState.h"

class ChessEngine
{
private:
    int depth_;
    GameState state_;
    // other metaparams?

public:
    // Constructor
    ChessEngine();
    ChessEngine(int depth);

    // Destructor
    ~ChessEngine();

    // Getters and Setters
    int getDepth();
    void setDepth(int depth);
    GameState getState();
    void setState(GameState state);

    // Methods
    void compChildren(GameState game); // set children attribute in GameState instance
    double score(GameState game); // score the current game state (leaf nodes)
    GameState eval(); // run the actual minimax algorithm
};