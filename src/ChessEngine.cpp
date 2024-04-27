#include "ChessEngine.h"
#include <iostream>
#include <string>
#include <float.h>
#include <omp.h>

ChessEngine::ChessEngine(int depth) {
  maxDepth_ = depth;
  for (int i = 0; i < 64; i++) {
    PAWN_B_PST[i] = PAWN_W_PST[63-i];
    KNIGHT_B_PST[i] = KNIGHT_W_PST[63-i];
    BISHOP_B_PST[i] = BISHOP_W_PST[63-i];
    ROOK_B_PST[i] = ROOK_W_PST[63-i];
    QUEEN_B_PST[i] = QUEEN_W_PST[63-i];
    KING_B_PST[i] = KING_W_PST[63-i];
  } //for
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

void ChessEngine::buildTree(GameState& gs, MoveNode& mn,
                                  int currDepth) {
  if (currDepth == maxDepth_) 
  return;
  Movelist moves;
  // std::cout << "Team: " << omp_get_team_num() << ", Thread ID: " << omp_get_thread_num() << ", GS Memory Address: " << &gs << ", Depth Level: " << currDepth << " , Player: " << gs.getCurrPlayer() << std::endl;
  int count = 0;
  movegen::legalmoves(moves, gs.getBoard());
  // if (currDepth == 0) std::cout << "Movelist size: " << moves.size() << std::endl;
  {
      for (auto move : moves) {
          MoveNode child (move);
          gs.getBoard().makeMove(move);
          buildTree(gs, child, currDepth + 1);
          gs.getBoard().unmakeMove(move); 
          mn.addChild(child);
          
          count += 1;
        }
    }
} //buildTree

// void ChessEngine::buildTreeSerial(GameState& gs, MoveNode& mn,
//                                   int currDepth) {
//   if (currDepth == maxDepth_) 
//   return;
//   Movelist moves;
//   // std::cout << "Team: " << omp_get_team_num() << ", Thread ID: " << omp_get_thread_num() << ", GS Memory Address: " << &gs << ", Depth Level: " << currDepth << " , Player: " << gs.getCurrPlayer() << std::endl;
//   int count = 0;
//   movegen::legalmoves(moves, gs.getBoard());
//   // if (currDepth == 0) std::cout << "Movelist size: " << moves.size() << std::endl;
//   for (auto move : moves) {
//     MoveNode child (move);
//     // std::cout << "Team: " << omp_get_team_num() << ", Thread ID: " << omp_get_thread_num() << ", GS Memory Address: " << &gs << std::endl; 
//     gs.getBoard().makeMove(move);
//     // std::cout << ", Depth Level: " << currDepth << ", Count: " << count<< std::endl;
//     buildTree(gs, child, currDepth + 1);
//     // std::cout << ", Depth Level: " << currDepth << ", Count: " << count<< std::endl;
//     gs.getBoard().unmakeMove(move);
//     #pragma omp critical
//     mn.addChild(child);
//     count += 1;
//   } 
// } //buildTree

void ChessEngine::playBestMove(GameState &gs, bool useAlphaBeta) {
  //Build the move tree
  MoveNode root;
  // std::cout << "HI" << std::endl;
  buildTree(gs, root, 0);
  // std::cout << "HELLO" << std::endl;
  //Init bestMove
  MoveNode bestMove;
  double bestScore = !gs.getCurrPlayer() ? -1e12 : 1e12;
  double testScore;
  
  for (MoveNode& child : root.getChildren()) {
    gs.getBoard().makeMove(child.getMove());
    testScore = useAlphaBeta ? scoreTreeAlphaBeta(gs, child, 0, -DBL_MAX, DBL_MAX) : scoreTree(gs, child, 0);
    gs.unmakeMove(child.getMove());
    // std::cout << "Test Move: " << uci::moveToSan(gs.getBoard(), child.getMove()) << "Test Score: " << testScore << "\n";
    if (!gs.getCurrPlayer() && testScore > bestScore) {
      bestScore = testScore;
      bestMove = child;
    } else if (gs.getCurrPlayer() && testScore < bestScore) {
      bestScore = testScore;
        bestMove = child;
    } //if  
  } //for

  // std::cout << "PLAYING MOVE: " << uci::moveToSan(gs.getBoard(), bestMove.getMove()) << "\n";
  gs.makeMove(bestMove.getMove());
} //playBestMove

double ChessEngine::scoreTree(GameState &gs, MoveNode& mn, int depth) {
  // std::cout << "SCORE TREE (not ab)" << std::endl;
  // std::cout << "max depth: " << maxDepth_ << std::endl;
  MoveNode bestMove;
  double bestScore = !gs.getCurrPlayer() ? -1e12 : 1e12;
  double testScore;

  // Base case
  if (mn.getChildren().size() == 0 || gs.isGameOver()) {
    // std::cout << "Score Position Depth: " << depth << std::endl;
    std::cout << "Score Position running in thread " << omp_get_thread_num() << std::endl;
    bestScore = scorePosition(gs);
    return bestScore;
  } else {
      if (depth == maxDepth_-2) {
        // std::cout << "Parallelized Depth: " << depth << std::endl;
        // PARALLELING FOR TASKS
        #pragma omp parallel 
        {
          #pragma omp single 
          {
            for (MoveNode& child : mn.getChildren()) {
                // std::cout << "Beginning of move loop running in thread: " << omp_get_thread_num() << std::endl;
                
                gs.getBoard().makeMove(child.getMove());
                #pragma omp task firstprivate(gs, child, depth)
                {
                testScore = scoreTree(gs, child, depth + 1);
                }
                gs.unmakeMove(child.getMove());
                
                // std::cout << "Post task running in thread: " << omp_get_thread_num() << std::endl;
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

  // Base case
  if (mn.getChildren().size() == 0 || gs.isGameOver()) {
    std::cout << "Score Position Depth: " << depth << std::endl;
    bestScore = scorePosition(gs);
    return bestScore;
  } else {
    // Perform Tree Search, Begin parallel region at second to last depth to parallelize score Position
    if (depth == maxDepth_-1) {
      // Parallelized Search
      std::cout << "Parallelized Depth: " << depth << std::endl;
      #pragma omp parallel 
      {
        #pragma omp single 
        {
          for (MoveNode& child : mn.getChildren()) {
              gs.getBoard().makeMove(child.getMove());
              #pragma omp task 
              {
                testScore = scoreTreeAlphaBeta(gs, child, depth + 1, alpha, beta);
              }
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
      }
    }
    else {
      // Serial Tree Search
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

