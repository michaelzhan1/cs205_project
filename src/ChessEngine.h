#include GameState.h

class ChessEngine
{
private:
    int depth;

    // other metaparams?

    


public:
    // Constructor
    ChessEngine(int depth);


    GameState getState();
    void setState(GameState state);


    void compChildren(GameState game);

    
    GameState eval();


    


}