#include <iostream>
#include "GameState.h"
#include "ChessEngine.h"

class Runner {
    ChessEngine engines[2];
    GameState state;

    public:
    // Default constructor
    Runner() {
        engines[0] = ChessEngine();
        engines[1] = ChessEngine();
        // need to load game state
    }

    // Constructor based on specified engines
    Runner(ChessEngine engine1, ChessEngine engine2, GameState state) {
        engines[0] = engine1;
        engines[1] = engine2;
        // need to load game state
    }

    // Destructor
    ~Runner() {
    }
    
    void run() {
        while (!state.isGameOver()) {
            // game logic
        }
    }
};


int main (int argc, char* argv[]) {
    Runner runner = Runner(); // modify this line to take command line args for running engine with different configurations
    // create engines based on parameters
    runner.run();
    return 0;
};