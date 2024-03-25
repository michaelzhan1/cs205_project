#include "GameState.h"

class ChessEngine
{
private:
    int depth_;
    GameState state_;
    // other metaparams?

    


public:
    // Constructor
    ChessEngine(int depth_);

    // Destructor
    ~ChessEngine();


    GameState getState();
    void setState(GameState state_);


    void compChildren(GameState game);

    
    GameState eval();


    


};