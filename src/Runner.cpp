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
    Runner(ChessEngine engine1, ChessEngine engine2) {
        engines[0] = engine1;
        engines[1] = engine2;
        // need to load game state
    }

    // Destructor
    ~Runner() {
    }
    
    void run() {
        while (!state.getGameOver()) {
            // game logic
        }
    }
};


int main (int argc, char* argv[]) {
    if (argc != 3) {
        std::cout << "Usage: ./Runner <engine1 depth> <engine2 depth>" << std::endl;
        return 1;
    }

    int depth1 = std::stoi(argv[1]);
    int depth2 = std::stoi(argv[2]);

    ChessEngine engine1 = ChessEngine(depth1);
    ChessEngine engine2 = ChessEngine(depth2);

    Runner runner = Runner(engine1, engine2);
    runner.run();
    return 0;
};