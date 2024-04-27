#include "ChessEngine.h"

int main (int argc, char* argv[]) {

    int depth = std::stoi(argv[1]);
    int alphaBeta = std::stoi(argv[2]);
    int rank, size, provided;

    MPI_Init_thread(&argc, &argv, MPI_THREAD_MULTIPLE, &provided);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    ChessEngine engine = ChessEngine(depth, rank, size);
    GameState state = GameState();

    while (!state.isGameOver()) {
        engine.playBestMove(state,alphaBeta);
    }    
}