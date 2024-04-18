#include "ChessEngine.h"
#include <iostream>
#include <string>
#include <float.h>

ChessEngine::ChessEngine(int depth) {
  depth_ = depth;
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
  return depth_;
} //getDepth

void ChessEngine::setDepth(int depth) {
  depth_ = depth;
} //setDepth

double ChessEngine::scorePosition(GameState& game) {
  /* ===== HCE's taken from Sophia, Bartek Spitza ===== */
  std::pair<GameResultReason, GameResult> res = game.getBoard().isGameOver();
  if (res.second == GameResult::DRAW) return 0;
  else if (res.second == GameResult::LOSE) return game.getCurrPlayer() == GameState::Player::WHITE ? MIN_EVAL : MAX_EVAL;
  
  int eval = 0;
  
  //std::vector<std::vector<char>> barr = game.getBoardArray();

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
                                  int currDepth, int maxDepth) {
  if (currDepth == maxDepth) return;
  
  Movelist moves;
  movegen::legalmoves(moves, gs.getBoard());
  
  for (auto move : moves) {
    MoveNode child (move);
    gs.getBoard().makeMove(move);
    buildTree(gs, child, currDepth + 1, maxDepth);
    gs.getBoard().unmakeMove(move);
    mn.addChild(child);
  } //for
} //buildTree

void ChessEngine::playBestMove(GameState &gs, int depth, bool useAlphaBeta) {
  //Build the move tree
  MoveNode root;
  buildTree(gs, root, 0, depth);

  //Init bestMove
  MoveNode bestMove;
  double bestScore = !gs.getCurrPlayer() ? -1e12 : 1e12;
  double testScore;
  
  for (MoveNode& child : root.getChildren()) {
    gs.getBoard().makeMove(child.getMove());
    testScore = useAlphaBeta ? scoreTreeAlphaBeta(gs, child, 0, -DBL_MAX, DBL_MAX) : scoreTree(gs, child, 0);
    gs.unmakeMove(child.getMove());
    if (!gs.getCurrPlayer() && testScore > bestScore) {
      bestScore = testScore;
      bestMove = child;
    } else if (gs.getCurrPlayer() && testScore < bestScore) {
      bestScore = testScore;
        bestMove = child;
    } //if  
  } //for

  std::cout << uci::moveToSan(gs.getBoard(), bestMove.getMove()) << "\n";
  gs.makeMove(bestMove.getMove());
} //playBestMove

double ChessEngine::scoreTree(GameState &gs, MoveNode& mn, int depth) {
  MoveNode bestMove;
  double bestScore = !gs.getCurrPlayer() ? -1e12 : 1e12;
  double testScore;

  // Base case
  if (mn.getChildren().size() == 0) {
    bestScore = scorePosition(gs);
    return bestScore;
  } else {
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
  } //if

  return bestScore;
} //scoreTree

double ChessEngine::scoreTreeAlphaBeta(GameState &gs, MoveNode& mn, int depth, double alpha, double beta) {
  MoveNode bestMove;
  double bestScore = !gs.getCurrPlayer() ? -1e12 : 1e12;
  double testScore;

  // Base case
  if (mn.getChildren().size() == 0) {
    bestScore = scorePosition(gs);
    return bestScore;
  } else {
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
  } //if

  return bestScore;
} //scoreTreeAlphaBeta


double ChessEngine::evalState(GameState &gs, int depth) {
  #ifdef ANALYSIS
  totalNodes++;
  #endif
  // end recursion if game is over (don't search past a repetition draw)
  if (depth == 0 || gs.isGameOver()) {
    #ifdef ANALYSIS
    if (depth == 0) {
      baseChildCount++;
    }
    #endif
    return scorePosition(gs);
  } //if

  Movelist moves;
  movegen::legalmoves(moves, gs.getBoard());
  Move bestMove;
    
  double bestScore;
  double testScore;
  if (gs.getCurrPlayer() == 0) {
    bestScore = -100000000;
  } else {
    bestScore = 100000000;
  } //if
  
  for (auto child : moves) {
    gs.getBoard().makeMove(child);
    testScore = evalState(gs, depth - 1);
    gs.getBoard().unmakeMove(child);
    // temporary fix for checkmate issue, weigh immediate checkmate more
    if (testScore == 100000) {
      testScore += depth;
    } //if
    
    if (testScore == -100000) {
      testScore -= depth;
    } //if
    
    if (gs.getCurrPlayer() == 0) {
      if (testScore > bestScore) {
        bestScore = testScore;
        bestMove = child;
      } //if
    } //if
    else {
      if (testScore < bestScore) {
        bestScore = testScore;
        bestMove = child;
      } //if
    } //if
  } //for

  if (depth == depth_) {
    std::cout << uci::moveToSan(gs.getBoard(), bestMove) << "\n";
    gs.getBoard().makeMove(bestMove);
  } //if

  return bestScore;  
} //evalState

double ChessEngine::evalStateAlphaBeta(GameState& gs, int depth, double alpha, double beta) {
  #ifdef ANALYSIS
  totalNodes++;
  #endif
  // end recursion if game is over (don't search past a repetition draw)
  if (depth == 0 || gs.isGameOver()) {
    #ifdef ANALYSIS
    if (depth == 0) {
      baseChildCount++;
    }
    #endif
    return scorePosition(gs);
  } //if

  Movelist moves;
  movegen::legalmoves(moves, gs.getBoard());
  
  Move bestMove;
  
  double bestScore;
  double testScore;
  if (gs.getCurrPlayer() == 0) {
    bestScore = -100000000;
  } else {
    bestScore = 100000000;
  } //if
  
  for (auto child : moves) {
    gs.getBoard().makeMove(child);
    testScore = evalStateAlphaBeta(gs, depth - 1, alpha, beta);
    gs.getBoard().unmakeMove(child);

    if (testScore == 100000) {
      testScore += depth;
    } //if
    
    if (testScore == -100000) {
      testScore -= depth;
    } //if
    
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

  if (depth == depth_) {
    std::cout << uci::moveToSan(gs.getBoard(), bestMove) << "\n";
    gs.getBoard().makeMove(bestMove);
  } //if

  return bestScore;
} //evalStateAlphaBeta
