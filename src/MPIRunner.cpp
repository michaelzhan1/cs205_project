#include "ChessEngine.h"
#include <chrono>
#include <vector>
#include <cmath>
#include <omp.h>

int main (int argc, char* argv[]) {

    int depth = std::stoi(argv[1]);
    int alphaBeta = std::stoi(argv[2]);

    int rank, size, provided;

    MPI_Init_thread(&argc, &argv, MPI_THREAD_MULTIPLE, &provided);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    ChessEngine engine = ChessEngine(depth, rank, size);
    GameState state = GameState();

    double start = MPI_Wtime();
    while (!state.isGameOver()) {
        engine.playBestMove(state,alphaBeta);
    }
    int t;
    double end = MPI_Wtime();
  
    #pragma omp parallel
        #pragma omp single
        t = omp_get_num_threads();
    
    if (rank == 0) std::cout << "p = " << size << ", t = " << t << ", Game Time = " << end-start << "[s]" << std::endl;
    MPI_Finalize();
}