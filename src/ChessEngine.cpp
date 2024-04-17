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

void ChessEngine::compChildren(GameState& game) {
  Movelist moves;
  movegen::legalmoves(moves, game.getBoard());
    
  for (const auto &move : moves) {
    game.addChild(move);
  } //for
} //compChildren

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
  Movelist moves;
  movegen::legalmoves(moves, gs.getBoard());

  if (currDepth == 0) {
    for (auto move : moves) {
      gs.addChild(MoveNode(move));
      gs.getBoard().makeMove(move);
      buildTree(gs, gs.children[gs.children.size() - 1],
                currDepth + 1, maxDepth);
      gs.getBoard().unmakeMove(move);
    } //for
  } else if (currDepth < maxDepth) {
    for (auto move : moves) {
      mn.addChild(MoveNode(move));
      gs.getBoard().makeMove(move);
      buildTree(gs, mn.getChildren()[mn.getChildren().size() - 1],
                currDepth + 1, maxDepth);
      gs.getBoard().unmakeMove(move);
    } //for
  } //if
} //buildTree

void ChessEngine::playBestMove(GameState &gs, int depth) {
  MoveNode mn;
  buildTree(gs, mn, 0, depth);
  MoveNode bestMove;
  bestMove.setScore(!gs.getCurrPlayer() ? -1e12 : 1e12);
  
  for (MoveNode& child : gs.children) {
    std::cout << child.getMove() << "\n";
    //gs.makeMove(child.getMove());
    MoveNode testMove = scoreTree(gs, child);
    //gs.unmakeMove(child.getMove());
    if (testMove.getScore() > bestMove.getScore()) {
      bestMove = testMove;
    } //if
  } //for

  std::cout << uci::moveToSan(gs.getBoard(), bestMove.getMove()) << "\n";
  gs.getBoard().makeMove(bestMove.getMove());
} //getBestMove

MoveNode& ChessEngine::scoreTree(GameState &gs, MoveNode& mn) {
  gs.makeMove(mn.getMove());

  MoveNode bestMove;
  bestMove.setScore(!gs.getCurrPlayer() ? -1e12 : 1e12);
  if (mn.getChildren().size() == 0) {
    mn.setScore(scorePosition(gs));
    gs.unmakeMove(mn.getMove());
    return mn;
  } else {
    for (MoveNode& child : mn.getChildren()) {
      //Get score from child
      std::cout << "TRYING: " << child.getMove() << "\n";
      MoveNode testMove = scoreTree(gs, child);
  
      //Adjust score for checkmates
      /*----------- FIX BELOW! ----------------------
      if (testMove.getScore() == 100000) {
        testMove.setScore(testMove.getScore() + depth);
      } else if (testMove.getScore() == -100000) {
        testMove.setScore(testMove.getScore() - depth);
      } //if
      -----------------------------------------------*/
      
      //And update bestMove, if applicable
      if (gs.getCurrPlayer() == 0) {
        if (testMove.getScore() > bestMove.getScore()) {
          bestMove = testMove;
        } //if
      } else {
        if (testMove.getScore() < bestMove.getScore()) {
          bestMove = testMove;
        } //if
      } //if
      
    } //for
  } //if

  gs.unmakeMove(mn.getMove());
  return bestMove;
} //scoreTree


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
