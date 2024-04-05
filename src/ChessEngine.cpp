#include "ChessEngine.h"
#include <iostream>
#include <string>
#include <float.h>

ChessEngine::ChessEngine(int depth) {
    depth_ = depth;
}

ChessEngine::~ChessEngine() {
  std::cout << "Engine Killed" << std::endl;
}

int ChessEngine::getDepth() {
    return depth_;
}

void ChessEngine::setDepth(int depth) {
    depth_ = depth;
}

void ChessEngine::compChildren(GameState& game) {
    Movelist moves;
    movegen::legalmoves(moves, game.getBoard());
    
    for (const auto &move : moves) {
      std::cout << move << "\n";
        game.addChild(move);
    } //for
}

double ChessEngine::scorePosition(GameState game) {
  /* ===== HCE's taken from Sophia, Bartek Spitza ===== */
  
  //piece values
  const int MIN_EVAL = -100000, MAX_EVAL = 100000;

  const int
    pVal = 100,
    nVal = 320,
    bVal = 330,
    rVal = 500,
    qVal = 900;

  //pos values
  int PAWN_W_PST[] = {
    0,  0,  0,  0,  0,  0,  0,  0,
    5, 10, 10,-20,-20, 10, 10,  5,
    5, -5,-10,  0,  0,-10, -5,  5,
    0,  0,  0, 20, 20,  0,  0,  0,
    5,  5, 10, 25, 25, 10,  5,  5,
    10, 10, 20, 30, 30, 20, 10, 10,
    50, 50, 50, 50, 50, 50, 50, 50,
    0,  0,  0,  0,  0,  0,  0,  0
  };

  int KNIGHT_W_PST[] = {
    -50,-40,-30,-30,-30,-30,-40,-50,
    -40,-20,  0,  5,  5,  0,-20,-40,
    -30,  5, 10, 15, 15, 10,  5,-30,
    -30,  0, 15, 20, 20, 15,  0,-30,
    -30,  5, 15, 20, 20, 15,  5,-30,
    -30,  0, 10, 15, 15, 10,  0,-30,
    -40,-20,  0,  0,  0,  0,-20,-40,
    -50,-40,-30,-30,-30,-30,-40,-50
  };

  int BISHOP_W_PST[] = {
    -20,-10,-10,-10,-10,-10,-10,-20,
    -10,  5,  0,  0,  0,  0,  5,-10,
    -10, 10, 10, 10, 10, 10, 10,-10,
    -10,  0, 10, 10, 10, 10,  0,-10,
    -10,  5,  5, 10, 10,  5,  5,-10,
    -10,  0,  5, 10, 10,  5,  0,-10,
    -10,  0,  0,  0,  0,  0,  0,-10,
    -20,-10,-10,-10,-10,-10,-10,-20
  };
  
  int ROOK_W_PST[] = {
    0,  0,  5,  10, 10, 5,  0,  0,
    -5,  0,  0,  0,  0,  0,  0, -5,
    -5,  0,  0,  0,  0,  0,  0, -5,
    -5,  0,  0,  0,  0,  0,  0, -5,
    -5,  0,  0,  0,  0,  0,  0, -5,
    -5,  0,  0,  0,  0,  0,  0, -5,
    5,  10, 10, 10, 10, 10, 10, 5,
    0,  0,  0,  0,  0,  0,  0,  0,
  };
  
  int QUEEN_W_PST[] = {
    -20,-10,-10, -5, -5,-10,-10,-20
    -10,  0,  5,  0,  0,  0,  0,-10,
    -10,  5,  5,  5,  5,  5,  0,-10,
    0,  0,  5,  5,  5,  5,  0, -5,
    -5,  0,  5,  5,  5,  5,  0, -5,
    -10,  0,  5,  5,  5,  5,  0,-10,
    -10,  0,  0,  0,  0,  0,  0,-10,
    -20,-10,-10, -5, -5,-10,-10,-20,
  };
  
  int KING_W_PST[] = {
    20,  30,  10,  0,   0,   10,  30,  20,
    20,  20,  0,   0,   0,   0,   20,  20,
    -10, -20, -20, -20, -20, -20, -20, -10,
    -20, -30, -30, -40, -40, -30, -30, -20,
    -30, -40, -40, -50, -50, -40, -40, -30,
    -30, -40, -40, -50, -50, -40, -40, -30,
    -30, -40, -40, -50, -50, -40, -40, -30,
    -30, -40, -40, -50, -50, -40, -40, -30,
  };

  int PAWN_B_PST[64];
  int KNIGHT_B_PST[64];
  int BISHOP_B_PST[64];
  int ROOK_B_PST[64];
  int QUEEN_B_PST[64];
  int KING_B_PST[64];

  for (int i = 0; i < 64; i++) {
      PAWN_B_PST[i] = PAWN_W_PST[63-i];
      KNIGHT_B_PST[i] = KNIGHT_W_PST[63-i];
      BISHOP_B_PST[i] = BISHOP_W_PST[63-i];
      ROOK_B_PST[i] = ROOK_W_PST[63-i];
      QUEEN_B_PST[i] = QUEEN_W_PST[63-i];
      KING_B_PST[i] = KING_W_PST[63-i];
  } //for

  std::pair<GameResultReason, GameResult> res = game.getBoard().isGameOver();
  if (res.second == GameResult::DRAW) return 0;
  else if (res.second == GameResult::LOSE) return game.getCurrPlayer() == GameState::Player::WHITE ? MIN_EVAL : MAX_EVAL;
  
  int eval = 0;
  std::vector<std::vector<char>> barr = game.getBoardArray();

  for (int i = 0; i < 8; i++) {
    for (int j = 0; j < 8; j++) {
      switch (barr[i][j]) {
      case 'P':
        eval += pVal + PAWN_W_PST[i * 8 + j];
        break;
      case 'N':
        eval += nVal + KNIGHT_W_PST[i * 8 + j];
        break;
      case 'B':
        eval += bVal + BISHOP_W_PST[i * 8 + j];
        break;
      case 'R':
        eval += rVal + ROOK_W_PST[i * 8 + j];
        break;
      case 'Q':
        eval += qVal + QUEEN_W_PST[i * 8 + j];
        break;
      case 'K':
        eval += KING_W_PST[i * 8 + j];
        break;
      case 'p':
        eval -= pVal + PAWN_B_PST[i * 8 + j];
        break;
      case 'n':
        eval -= nVal + KNIGHT_B_PST[i * 8 + j];
        break;
      case 'b':
        eval -= bVal + BISHOP_B_PST[i * 8 + j];
        break;
      case 'r':
        eval -= rVal + ROOK_B_PST[i * 8 + j];
        break;
      case 'q':
        eval -= qVal + QUEEN_B_PST[i * 8 + j];
        break;
      case 'k':
        eval -= KING_B_PST[i * 8 + j];
        break;
      } //switch
    } //for
  } //for
  return eval;
} //scorePos

double ChessEngine::evalState(GameState gs, int depth) {
  // end recursion if game is over (don't search past a repetition draw)
  if (depth == 0 || gs.isGameOver()) {
    return scorePosition(gs);
  }

  compChildren(gs);
  //GameState* bestState = nullptr;
  Move bestMove;
  
  double bestScore;
  double testScore;
  if (gs.getCurrPlayer() == 0) {
    bestScore = -100000000;
  }
  else {
    bestScore = 100000000;
  }
  for (auto child : gs.children) {
    gs.getBoard().makeMove(child);
    testScore = evalState(gs, depth - 1);
    gs.getBoard().unmakeMove(child);
    // temporary fix for checkmate issue, weigh immediate checkmate more
    if (testScore == 100000) {
      testScore += depth;
    }
    if (testScore == -100000) {
      testScore -= depth;
    }
    if (gs.getCurrPlayer() == 0) {
        if (testScore > bestScore) {
            bestScore = testScore;
            bestMove = child;
        }
    }
    else {
        if (testScore < bestScore) {
            bestScore = testScore;
            bestMove = child;
        }
    }
  }
//   std::cout << "BEST SCORE FOUND: " << bestScore << "\n";
  if (depth == depth_) {
    gs.getBoard().makeMove(bestMove);;
  }

  return bestScore;  
}

double ChessEngine::evalStateAlphaBeta(GameState& gs, int depth, double alpha, double beta) {
    if (depth == 0 || gs.isGameOver()) {
    return scorePosition(gs);
  }

    Movelist moves;
    movegen::legalmoves(moves, gs.getBoard());
  
  Move bestMove;
  
  double bestScore;
  double testScore;
  if (gs.getCurrPlayer() == 0) {
    bestScore = -100000000;
  }
  else {
    bestScore = 100000000;
  }
  for (auto child : moves) {
    gs.getBoard().makeMove(child);
    testScore = evalStateAlphaBeta(gs, depth - 1, alpha, beta);
    gs.getBoard().unmakeMove(child);
    
    if (gs.getCurrPlayer() == 0) {
      if (testScore > bestScore) {
        bestScore = testScore;
        bestMove = child;
      }
      alpha = std::max(alpha, bestScore);
    }
    else {
      if (testScore < bestScore) {
          bestScore = testScore;
          bestMove = child;
      }
      beta = std::min(beta, bestScore);
    }

    // pruning condition
    if (beta <= alpha) {
      break;
    }
  }
//   std::cout << "BEST SCORE FOUND: " << bestScore << "\n";
  if (depth == depth_) {
    std::cout << uci::moveToSan(gs.getBoard(), bestMove);
    gs.getBoard().makeMove(bestMove);
  }

  return bestScore;
}
