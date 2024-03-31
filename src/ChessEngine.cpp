#include "ChessEngine.h"
#include <iostream>
#include <string>
#include <float.h>

ChessEngine::ChessEngine(int player) {
    depth_ = 3;
    player_ = player;
    state_ = GameState();
    std::string playerString = player == 0 ? "white" : "black";
    std::cout << "Engine " << playerString << " born with default depth " << depth_ << std::endl;
}

ChessEngine::ChessEngine(int player, int depth) {
    depth_ = depth;
    player_ = player;
    state_ = GameState();
    std::string playerString = player == 0 ? "white" : "black";
    std::cout << "Engine " << playerString << " born with depth " << depth_ << std::endl;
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

GameState& ChessEngine::getState() {
    return state_;
}

void ChessEngine::setState(GameState state) {
    state_ = state;
}

void ChessEngine::compChildren(GameState& game) {
    Movelist moves;
    movegen::legalmoves(moves, game.getBoardCopy());

    for (const auto &move : moves) {
        game.addChild(move);
    } //for
}

void ChessEngine::compChildren() {
    Movelist moves;
    movegen::legalmoves(moves, state_.getBoardCopy());

    for (const auto &move : moves) {
        state_.addChild(move);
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
    qVal = 900,
    kVal = 2000;

  //pos values
  int PAWN_B_PST[] = {
    0,  0,  0,  0,  0,  0,  0,  0,
    5, 10, 10,-20,-20, 10, 10,  5,
    5, -5,-10,  0,  0,-10, -5,  5,
    0,  0,  0, 20, 20,  0,  0,  0,
    5,  5, 10, 25, 25, 10,  5,  5,
    10, 10, 20, 30, 30, 20, 10, 10,
    50, 50, 50, 50, 50, 50, 50, 50,
    0,  0,  0,  0,  0,  0,  0,  0
  };

  int KNIGHT_B_PST[] = {
    -50,-40,-30,-30,-30,-30,-40,-50,
    -40,-20,  0,  5,  5,  0,-20,-40,
    -30,  5, 10, 15, 15, 10,  5,-30,
    -30,  0, 15, 20, 20, 15,  0,-30,
    -30,  5, 15, 20, 20, 15,  5,-30,
    -30,  0, 10, 15, 15, 10,  0,-30,
    -40,-20,  0,  0,  0,  0,-20,-40,
    -50,-40,-30,-30,-30,-30,-40,-50
  };

  int BISHOP_B_PST[] = {
    -20,-10,-10,-10,-10,-10,-10,-20,
    -10,  5,  0,  0,  0,  0,  5,-10,
    -10, 10, 10, 10, 10, 10, 10,-10,
    -10,  0, 10, 10, 10, 10,  0,-10,
    -10,  5,  5, 10, 10,  5,  5,-10,
    -10,  0,  5, 10, 10,  5,  0,-10,
    -10,  0,  0,  0,  0,  0,  0,-10,
    -20,-10,-10,-10,-10,-10,-10,-20
  };
  
  int ROOK_B_PST[] = {
    0,  0,  5,  10, 10, 5,  0,  0,
    -5,  0,  0,  0,  0,  0,  0, -5,
    -5,  0,  0,  0,  0,  0,  0, -5,
    -5,  0,  0,  0,  0,  0,  0, -5,
    -5,  0,  0,  0,  0,  0,  0, -5,
    -5,  0,  0,  0,  0,  0,  0, -5,
    5,  10, 10, 10, 10, 10, 10, 5,
    0,  0,  0,  0,  0,  0,  0,  0,
  };
  
  int QUEEN_B_PST[] = {
    -20,-10,-10, -5, -5,-10,-10,-20
    -10,  0,  5,  0,  0,  0,  0,-10,
    -10,  5,  5,  5,  5,  5,  0,-10,
    0,  0,  5,  5,  5,  5,  0, -5,
    -5,  0,  5,  5,  5,  5,  0, -5,
    -10,  0,  5,  5,  5,  5,  0,-10,
    -10,  0,  0,  0,  0,  0,  0,-10,
    -20,-10,-10, -5, -5,-10,-10,-20,
  };
  
  int KING_B_PST[] = {
    20,  30,  10,  0,   0,   10,  30,  20,
    20,  20,  0,   0,   0,   0,   20,  20,
    -10, -20, -20, -20, -20, -20, -20, -10,
    -20, -30, -30, -40, -40, -30, -30, -20,
    -30, -40, -40, -50, -50, -40, -40, -30,
    -30, -40, -40, -50, -50, -40, -40, -30,
    -30, -40, -40, -50, -50, -40, -40, -30,
    -30, -40, -40, -50, -50, -40, -40, -30,
  };

  int PAWN_W_PST[64];
  int KNIGHT_W_PST[64];
  int BISHOP_W_PST[64];
  int ROOK_W_PST[64];
  int QUEEN_W_PST[64];
  int KING_W_PST[64];

  for (int i = 0; i < 64; i++) {
      PAWN_W_PST[i] = PAWN_B_PST[63-i];
      KNIGHT_W_PST[i] = KNIGHT_B_PST[63-i];
      BISHOP_W_PST[i] = BISHOP_B_PST[63-i];
      ROOK_W_PST[i] = ROOK_B_PST[63-i];
      QUEEN_W_PST[i] = QUEEN_B_PST[63-i];
      KING_W_PST[i] = KING_B_PST[63-i];
  } //for

  std::pair<GameResultReason, GameResult> res = state_.getBoard().isGameOver();
  if (res.second == GameResult::DRAW) return 0;
  else if (res.second == GameResult::LOSE) return state_.getCurrPlayer() == GameState::Player::WHITE ? MIN_EVAL : MAX_EVAL;
  
  int eval = 0;
  std::vector<std::vector<char>> barr = state_.getBoardArray();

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

GameState ChessEngine::eval() {
  compChildren();
  GameState bestState;
  double bestScore;
  double testScore;
  for (auto child : state_.children) {
    testScore = evalHelper_(state_, 0, state_.getCurrPlayer());
    if (player_ == 0) {
            if (testScore > bestScore) {
                bestScore = testScore;
                bestState = child;
            }
        }
        if (player_ == 1) {
            if (testScore < bestScore) {
                bestScore = testScore;
                bestState = child;
            }
        }
    }
    return bestState;
}

GameState ChessEngine::evalState(GameState gs) {
  state_ = gs;
  compChildren();
  GameState bestState;
  double bestScore;
  double testScore;
  for (auto child : state_.children) {
    testScore = evalHelper_(child, 0, 1 - state_.getCurrPlayer());
    if (player_ == 1) {
            if (testScore > bestScore) {
                bestScore = testScore;
                bestState = child;
            }
        }
        if (player_ == 0) {
            if (testScore < bestScore) {
                bestScore = testScore;
                bestState = child;
            }
        }
    }
    return bestState;
}

double ChessEngine::evalHelper_(GameState curr, int currDepth, int currPlayer){
    // base case: at a leaf node, return score of the leaf node
    if (currDepth >= depth_) {
        return scorePosition(curr);
    }

    // compute children
    compChildren(curr);

    double bestScore = currPlayer == 0 ? -DBL_MAX : DBL_MAX;
    double testScore;

    for (auto child : curr.children) {
        testScore = evalHelper_(child, currDepth + 1, 1 - currPlayer);
        if (currPlayer == 0) {
            bestScore = std::max(bestScore, testScore);
        } else {
            bestScore = std::min(bestScore, testScore);
        }
    }

    return bestScore;
}
