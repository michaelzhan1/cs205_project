#include "ChessEngine.h"
#include "GameState.h"
#include <mpi.h>
#include <iostream>

void packMove(int* buf, Move move) {
    buf[0] = move.typeOf();
    buf[1] = move.from().index();
    buf[2] = move.to().index();
    buf[3] = move.promotionType();
}

Move unpackMove(const int buf[]) {

    switch (buf[0]) {
        case Move::NULL_MOVE:
            return Move().make<Move::NULL_MOVE>(Square(buf[1]),Square(buf[2]),PieceType::underlying(buf[3]));
            break;
        case Move::NORMAL:
            return Move().make<Move::NORMAL>(Square(buf[1]),Square(buf[2]),PieceType::underlying(buf[3]));
            break;
        case Move::PROMOTION:
            return Move().make<Move::PROMOTION>(Square(buf[1]),Square(buf[2]),PieceType::underlying(buf[3]));
            break;
        case Move::ENPASSANT:
            return Move().make<Move::ENPASSANT>(Square(buf[1]),Square(buf[2]),PieceType::underlying(buf[3]));
            break;
        case Move::CASTLING:
            return Move().make<Move::CASTLING>(Square(buf[1]),Square(buf[2]),PieceType::underlying(buf[3]));
            break;
    }
    return Move();      
} 

int main (int argc, char* argv[]) {

    // MPI and game intialization
    int depth = std::stoi(argv[1]);
    int rank, size, provided;

    MPI_Init_thread(&argc, &argv, MPI_THREAD_MULTIPLE, &provided);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    GameState state = GameState();
    ChessEngine engine = ChessEngine(depth);

    int* sendMoveBuf = new int[4];
    int* recvMoveBuf = new int[4*size];

    int sendScoreBuf;
    int* recvScoreBuf = new int[size];
    
    // Start while loop here
    engine.compChildren(state);

    // Calculate indices
    int numChildren = state.getNumChildren();

    int quot = numChildren/size;
    int start = rank * quot;
    int end = start + quot - 1; 

    const int rem = numChildren % size;
    if (rank < rem) {
        start += rank;
        end += rank + 1;
    }
    else {
        start += rem;
        end += rem; 
    }

    std::cout << "Rank " << rank << " has indices " << start << " through " << end << "\n";

    // Get best move (replace with actual functions)
    Move localBestMove = Move().make<0>(Square(1),Square(22),PieceType::underlying(3));
    int localBestScore = rank * rank;

    // Pack best move and score into buffers
    packMove(sendMoveBuf, localBestMove);
    sendScoreBuf = localBestScore;
    
    // if (rank == 0) {

    //     std::cout << "packed move:\n";
    //     for (int i = 0; i < 4; i++) {
    //         std::cout << sendBuf[i] << "\n";
    //     }
    
    //     std::cout << "unpacked move:\n";
    //     Move m = unpackedMove(sendBuf);
    
    //     std::cout << m.typeOf() << "\n";
    //     std::cout << m.from().index() << "\n";
    //     std::cout << m.to().index() << "\n";
    //     std::cout << int(m.promotionType()) << "\n";
    // }

    // Wait for all ranks to get their best move (synchronization)
    MPI_Barrier(MPI_COMM_WORLD);

    // All gather local best moves and local best scores
    MPI_Allgather(sendMoveBuf,4,MPI_INT,recvMoveBuf,4,MPI_INT,MPI_COMM_WORLD);
    MPI_Allgather(&sendScoreBuf,1,MPI_INT,recvScoreBuf,1,MPI_INT,MPI_COMM_WORLD);

    // if (rank == 0) {
    //     for (int i = 0; i < size; i++) {
    //         std::cout << recvScoreBuf[i] << "\n";
    //     }
    // }

    // Get best score and reconstruct corresponding move
    int bestRank = 0;
    int bestScore = 0; //ABSOLUTE VALUE???
    for (int i = 0; i < size; i++) {
        if (recvScoreBuf[i] > bestScore) {
            bestRank = i;
            bestScore = recvScoreBuf[i];
        }
    }

    int packedGlobalBestMove[4] = {recvScoreBuf[bestRank*4],recvScoreBuf[bestRank*4 + 1], recvScoreBuf[bestRank*4 + 2],
    recvScoreBuf[bestRank+ 3]};
    Move globalBestMove = unpackMove(packedGlobalBestMove);

    // Make best move

    // End while loop

    return 0;
}