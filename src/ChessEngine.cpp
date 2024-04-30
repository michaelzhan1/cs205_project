#include "ChessEngine.h"
#include <iostream>
#include <string>
#include <float.h>
#include <omp.h>

ChessEngine::ChessEngine(int depth, int rank, int size) {
  maxDepth_ = depth;
  for (int i = 0; i < 64; i++) {
    PAWN_B_PST[i] = PAWN_W_PST[63-i];
    KNIGHT_B_PST[i] = KNIGHT_W_PST[63-i];
    BISHOP_B_PST[i] = BISHOP_W_PST[63-i];
    ROOK_B_PST[i] = ROOK_W_PST[63-i];
    QUEEN_B_PST[i] = QUEEN_W_PST[63-i];
    KING_B_PST[i] = KING_W_PST[63-i];
  } //for
  rank_ = rank;
  size_ = size;
} //Constructor

ChessEngine::~ChessEngine() {
} //Destructor

int ChessEngine::getDepth() {
  return maxDepth_;
} //getDepth

void ChessEngine::setDepth(int depth) {
  maxDepth_ = depth;
} //setDepth

double ChessEngine::scorePosition(GameState& game) {
  /* ===== HCE's taken from Sophia, Bartek Spitza ===== */
  std::pair<GameResultReason, GameResult> res = game.getBoard().isGameOver();
  if (res.second == GameResult::DRAW) return 0;
  else if (res.second == GameResult::LOSE) return game.getCurrPlayer() == GameState::Player::WHITE ? MIN_EVAL : MAX_EVAL;
  
  int eval = 0;

  for (int i = 0; i < 8; i++) {
    for (int j = 0; j < 8; j++) {
      switch (game.getBoard().board_[i * 8 + j]) {
      case 0:
        eval += pVal + PAWN_W_PST[i * 8 + j];
        break;
      case 1:
        eval += nVal + KNIGHT_W_PST[i * 8 + j];
        break;
      case 2:
        eval += bVal + BISHOP_W_PST[i * 8 + j];
        break;
      case 3:
        eval += rVal + ROOK_W_PST[i * 8 + j];
        break;
      case 4:
        eval += qVal + QUEEN_W_PST[i * 8 + j];
        break;
      case 5:
        eval += KING_W_PST[i * 8 + j];
        break;
      case 6:
        eval -= pVal + PAWN_B_PST[i * 8 + j];
        break;
      case 7:
        eval -= nVal + KNIGHT_B_PST[i * 8 + j];
        break;
      case 8:
        eval -= bVal + BISHOP_B_PST[i * 8 + j];
        break;
      case 9:
        eval -= rVal + ROOK_B_PST[i * 8 + j];
        break;
      case 10:
        eval -= qVal + QUEEN_B_PST[i * 8 + j];
        break;
      case 11:
        eval -= KING_B_PST[i * 8 + j];
        break;
      } //switch
    } //for
  } //for
  return eval;
} //scorePos

void ChessEngine::buildTree_(GameState& gs, MoveNode& mn, int currDepth) {
  if (currDepth == maxDepth_) 
  return;
  Movelist moves;
  int count = 0;
  movegen::legalmoves(moves, gs.getBoard());
  if (omp_get_level() == 0) {
        size_t child_size = moves.size();
        #pragma omp parallel for firstprivate(gs, currDepth) shared(mn) schedule(dynamic)
        for (size_t i = 0; i < child_size; i++) {
        //for (auto move : moves) {
            // std::cout << "PARALLEL FOR " << std::endl;
            Move move = moves[i];
            MoveNode child (move);
            // #pragma omp critical
            // std::cout << "Depth: " << currDepth << "Thread: " << omp_get_thread_num() << "Par Level " << omp_get_level() << "MN address " << &mn << "Child address " << &child << std::endl;
            gs.getBoard().makeMove(move);
            buildTree_(gs, child, currDepth + 1);
            gs.getBoard().unmakeMove(move); 

            #pragma omp critical
            mn.addChild(child);
            
            count += 1;
          }
      }
      else {
        for (auto move : moves) {
            // std::cout << "Depth: " << currDepth << "TID " << omp_get_thread_num() << "Level: " << omp_get_level() << std::endl;
            MoveNode child (move);
            gs.getBoard().makeMove(move);
            buildTree_(gs, child, currDepth + 1);
            gs.getBoard().unmakeMove(move); 
            mn.addChild(child);
            
            count += 1;
          }
  }
} //buildTree_

void ChessEngine::buildTree(GameState& gs, MoveNode& mn,
                                  int currDepth) {
  // std::cout << "BUILD" << std::endl;
  if (currDepth == maxDepth_) 
  return;
  Movelist moves;
  movegen::legalmoves(moves, gs.getBoard());


  int start = 0;
  int end = moves.size() - 1;

  // Calculate start and end indices
  if (currDepth == 0) {
    std::pair<int,int> indices = getProcessIndices(moves.size());
    start = indices.first;
    end = indices.second;
  }
  
  // Build subtrees on specified indices
  for (int i = start; i <= end; i++) {
    MoveNode child (moves[i]);
    gs.getBoard().makeMove(moves[i]);
    buildTree_(gs, child, currDepth + 1);
    gs.getBoard().unmakeMove(moves[i]);
    mn.addChild(child);
  } //for
} //buildTree


void ChessEngine::playBestMove(GameState &gs, bool useAlphaBeta) {
  //Build the move tree
  MoveNode root;
  buildTree(gs, root, 0);
  //Init bestMove
  MoveNode localBestMove;
  double localBestScore = !gs.getCurrPlayer() ? -1e6 : 1e6;
  double localTestScore;
  
  // Get local best move
  for (MoveNode& child : root.getChildren()) {
    gs.getBoard().makeMove(child.getMove());
    localTestScore = useAlphaBeta ? scoreTreeAlphaBeta(gs, child, 0, -DBL_MAX, DBL_MAX) : scoreTree(gs, child, 0);
    gs.unmakeMove(child.getMove());
    if (!gs.getCurrPlayer() && localTestScore > localBestScore) {
      localBestScore = localTestScore;
      localBestMove = child;
    } else if (gs.getCurrPlayer() && localTestScore < localBestScore) {
      localBestScore = localTestScore;
      localBestMove = child;
    } //if  
  } //for


  // Gather all local best moves in rank 0
  int* sendMoveBuf = packMove(localBestMove.getMove());;
  int* recvMoveBuf = new int[4*size_];

  int sendScoreBuf = localBestScore;
  int* recvScoreBuf = new int[size_];

  int globalBestMoveBuf[4];
  
  MPI_Barrier(MPI_COMM_WORLD);
  MPI_Gather(sendMoveBuf,4,MPI_INT,recvMoveBuf,4,MPI_INT,0,MPI_COMM_WORLD);
  MPI_Gather(&sendScoreBuf,1,MPI_INT,recvScoreBuf,1,MPI_INT,0,MPI_COMM_WORLD);
 
  //Get global best move
  if (rank_ == 0) {
    int bestRank = 0;
    double globalBestScore = !gs.getCurrPlayer() ? -1e6 : 1e6;
    for (int i = 0; i < size_; i++) {
      if (!gs.getCurrPlayer() && recvScoreBuf[i] > globalBestScore) {
          bestRank = i;
          globalBestScore = recvScoreBuf[i];
      }
      else if (gs.getCurrPlayer() && recvScoreBuf[i] < globalBestScore) {
        bestRank = i;
        globalBestScore = recvScoreBuf[i];
      }
    } //for

    // Pack global best move to be broadcast
    for (int i = 0; i < 4; i++) {globalBestMoveBuf[i] = recvMoveBuf[bestRank*4+i];}
  }
  
  // Broadcast global best move
  MPI_Bcast(globalBestMoveBuf,4,MPI_INT,0,MPI_COMM_WORLD);
  
  // Make global best move
  Move globalBestMove = unpackMove(globalBestMoveBuf);

  #pragma omp single
  if (rank_ == 0){std::cout << uci::moveToSan(gs.getBoard(), globalBestMove) << "\n";}
  
  gs.getBoard().makeMove(globalBestMove);
} //getBestMove

double ChessEngine::scoreTree(GameState &gs, MoveNode& mn, int depth) {
  MoveNode bestMove;
  double bestScore = !gs.getCurrPlayer() ? -1e12 : 1e12;
  double testScore;

  // Base case
  if (mn.getChildren().size() == 0 || gs.isGameOver()) {
    testScore = scorePosition(gs);
    return testScore;
  } else {
      if (depth == maxDepth_-2) {
        // PARALLELING FOR TASKS
        #pragma omp parallel for firstprivate(gs) private (testScore) shared(bestScore, bestMove) schedule(static)
        for (MoveNode& child : mn.getChildren()) {

            gs.getBoard().makeMove(child.getMove());
            testScore = scoreTree(gs, child, depth + 1);
            gs.unmakeMove(child.getMove());
            // std::cout << "Test Move: " << uci::moveToSan(gs.getBoard(), child.getMove()) << "Test Score: " << testScore << std::endl;
            // Adjust score for checkmates
            if (testScore == 100000) {
              testScore -= depth;
            } else if (testScore == -100000) {
              testScore += depth;
            } //if

            // Update bestMove
            #pragma omp critical 
            {
            if (!gs.getCurrPlayer() && testScore > bestScore) {
              bestScore = testScore;
              bestMove = child;
            } else if (gs.getCurrPlayer() && testScore < bestScore) {
              bestScore = testScore;
              bestMove = child;
            } //if 
          } //for
        }
      }
      else {
        // SERIAL TREE SEARCH
        for (MoveNode& child : mn.getChildren()) {
          gs.getBoard().makeMove(child.getMove());
          testScore = scoreTree(gs, child, depth + 1);
          gs.unmakeMove(child.getMove());

          // Adjust score for checkmates
          if (testScore == 100000) {
            testScore -= depth;
          } else if (testScore == -100000) {
            testScore += depth;
          } //if

          // Update bestMove
          if (!gs.getCurrPlayer() && testScore > bestScore) {
            bestScore = testScore;
            bestMove = child;
          } else if (gs.getCurrPlayer() && testScore < bestScore) {
            bestScore = testScore;
            bestMove = child;
          } //if  
        } //for
      }
  } //if

  return bestScore;
} //scoreTree

double ChessEngine::scoreTreeAlphaBeta(GameState &gs, MoveNode& mn, int depth, double alpha, double beta) {
  MoveNode bestMove;
  double bestScore = !gs.getCurrPlayer() ? -1e12 : 1e12;
  double testScore;
  bool pruneFlag;

  // Base case
  if (mn.getChildren().size() == 0 || gs.isGameOver()) {
    bestScore = scorePosition(gs);
    return bestScore;
  } else {
    // if second to last tree layer, parallelize for
    if (depth == maxDepth_-2) {
      std::vector<MoveNode> children = mn.getChildren();
      size_t child_size = mn.getChildren().size();
      #pragma omp parallel for firstprivate(gs) private (testScore) shared(bestScore, bestMove, pruneFlag) schedule(static)
      for (size_t i = 0; i < child_size; i++) {
      //for (MoveNode& child : mn.getChildren()) { 
        if (!pruneFlag) {
          MoveNode& child = children[i];
          gs.getBoard().makeMove(child.getMove());
          testScore = scoreTreeAlphaBeta(gs, child, depth + 1, alpha, beta);
          gs.unmakeMove(child.getMove());

          // Adjust score for checkmates
          if (testScore == 100000) {
            testScore -= depth;
          } else if (testScore == -100000) {
            testScore += depth;
          } //if

          // update best move
         #pragma omp critical
          {
          if (gs.getCurrPlayer() == 0) {
            if (testScore > bestScore) {
              bestScore = testScore;
              bestMove = child;
            } //if
            alpha = std::max(alpha, bestScore);
          } //if
          else {
            if (testScore < bestScore) {
              bestScore = testScore;
              bestMove = child;
            } //if
            beta = std::min(beta, bestScore);
          } //if
          }

          // pruning condition
          if (beta <= alpha || alpha == 100000 || beta == -100000) {
            pruneFlag = true;
          } //if
        }
      } //for
    }
    else {
      // all other layers, run serially
      for (MoveNode& child : mn.getChildren()) { 
        gs.getBoard().makeMove(child.getMove());
        testScore = scoreTreeAlphaBeta(gs, child, depth + 1, alpha, beta);
        gs.unmakeMove(child.getMove());

        // Adjust score for checkmates
        if (testScore == 100000) {
          testScore -= depth;
        } else if (testScore == -100000) {
          testScore += depth;
        } //if

        // update best move
        if (gs.getCurrPlayer() == 0) {
          if (testScore > bestScore) {
            bestScore = testScore;
            bestMove = child;
          } //if
          alpha = std::max(alpha, bestScore);
        } //if
        else {
          if (testScore < bestScore) {
            bestScore = testScore;
            bestMove = child;
          } //if
          beta = std::min(beta, bestScore);
        } //if

        // pruning condition
        if (beta <= alpha || alpha == 100000 || beta == -100000) {
          break;
        } //if
      } //for
    }
  } //if

  return bestScore;
} //scoreTreeAlphaBeta

std::pair<int,int> ChessEngine::getProcessIndices(int numChildren) {

    int start, end;
    int quot = numChildren/size_;
    
    // Number of children is greater than procesors
    if (quot > 0) {
      
      start = rank_ * quot;
      end = start + quot - 1; 

      const int rem = numChildren % size_;
      if (rank_ < rem) {
          start += rank_;
          end += rank_ + 1;
      }
      else {
          start += rem;
          end += rem; 
      }
    }

    // Number of children is smaller than number of processors
    else {
      if (rank_ < numChildren) {
        start = rank_;
        end = rank_;
      }
      else {
        start = 0;
        end = -1;
      }
    }

  return std::pair<int, int> {start,end};
}

int* ChessEngine::packMove(Move move) {
  int* buf = new int[4];
  buf[0] = move.typeOf();
  buf[1] = move.from().index();
  buf[2] = move.to().index();
  buf[3] = move.promotionType();
  return buf;
}

Move ChessEngine::unpackMove(const int buf[]) {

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
