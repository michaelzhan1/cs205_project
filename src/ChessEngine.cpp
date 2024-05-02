#include <iostream>
#include <string>
#include <float.h>
#include "ChessEngine.h"

/* ===== CONSTRUCTORS ===== */
/**
 * Constructor
 * 
 * Initialize private variables, and generate the PST for the black pieces
 * 
 * @param depth the depth of the game tree
 * @param rank the rank of the processor
 * @param size the number of processors
 * @return a ChessEngine object
*/
ChessEngine::ChessEngine(int depth, int rank, int size) {
  for (int i = 0; i < 64; i++) {
    PAWN_B_PST[i] = PAWN_W_PST[63-i];
    KNIGHT_B_PST[i] = KNIGHT_W_PST[63-i];
    BISHOP_B_PST[i] = BISHOP_W_PST[63-i];
    ROOK_B_PST[i] = ROOK_W_PST[63-i];
    QUEEN_B_PST[i] = QUEEN_W_PST[63-i];
    KING_B_PST[i] = KING_W_PST[63-i];
  } //for
  _maxDepth = depth;
  _rank = rank;
  _size = size;
} //Constructor

/**
 * Destructor
*/
ChessEngine::~ChessEngine() {}
/* ===== END CONSTRUCTORS ===== */


/* ===== GETTERS/SETTERS ===== */
/**
 * Get the max depth of the game tree
 * @return the max depth of the game tree
*/
int ChessEngine::getDepth() {return _maxDepth;}

/**
 * Set the max depth of the game tree
 * @param depth the new max depth of the game tree
*/
void ChessEngine::setDepth(int depth) {_maxDepth = depth;}
/* ===== END GETTERS/SETTERS ===== */


/* ===== GAME TREE ===== */
/**
 * Score a current chess position
 * 
 * This function scores a chess position based on the piece-square tables
 * 
 * @param game a GameState object with a certain board position
 * @return a double representing the score of the position
*/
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

/**
 * Build a game tree
 * 
 * Builds a tree of MoveNodes with mn as the root, and depth _maxDepth.
 * The tree is based on the current board position stored in gs.
 * Assigns MPI ranks to expand the first layer of the tree, then calls the 
 * recursive function buildTree_ to expand the rest of the tree.
 * 
 * @param gs a GameState object with the current board position
 * @param mn a MoveNode object to be the root of the tree
*/
void ChessEngine::buildTree(GameState& gs, MoveNode& mn) {
  // Generate moves
  Movelist moves;
  movegen::legalmoves(moves, gs.getBoard());

  // Calculate start and end indices for each rank
  int start = 0;
  int end = moves.size() - 1;
  std::pair<int,int> indices = getProcessIndices(moves.size());
  start = indices.first;
  end = indices.second;

  // Build subtrees on specified indices
  for (int i = start; i <= end; i++) {
    MoveNode child (moves[i]);
    gs.getBoard().makeMove(moves[i]);
    buildTree_(gs, child, 1);
    gs.getBoard().unmakeMove(moves[i]);
    mn.addChild(child);
  } //for
} //buildTree

/**
 * Recursive helper function to build the game tree
 * 
 * Recursively builds a game tree with mn as the root of the current subtree.
 * Stops with base case currDepth == _maxDepth.
 * Uses OpenMP to parallelize the first recursive layer for further parallelism.
 * Expands subtrees by making moves, building the tree, and unmaking moves.
 * 
 * @param gs a GameState object with the current board position
 * @param mn the current root of the subtree
 * @param currDepth the depth of the current node
*/
void ChessEngine::buildTree_(GameState& gs, MoveNode& mn, int currDepth) {
  // Base case
  if (currDepth == _maxDepth) return;

  // Generate moves
  Movelist moves;
  movegen::legalmoves(moves, gs.getBoard());

  // Parallelize first layer
  if (omp_get_level() == 0) {
    size_t child_size = moves.size();

    #pragma omp parallel for firstprivate(gs, currDepth) shared(mn) schedule(dynamic)
    for (size_t i = 0; i < child_size; i++) {
      Move move = moves[i];
      MoveNode child (move);
      gs.getBoard().makeMove(move);
      buildTree_(gs, child, currDepth + 1);
      gs.getBoard().unmakeMove(move); 

      #pragma omp critical
      mn.addChild(child);
    } //for
  } //if
  
  // Serial tree search on other layers
  else {
    for (auto move : moves) {
      MoveNode child (move);
      gs.getBoard().makeMove(move);
      buildTree_(gs, child, currDepth + 1);
      gs.getBoard().unmakeMove(move); 
      mn.addChild(child);
    } //for
  } //else
} //buildTree_

/**
 * Play the best move based on the move tree
 * 
 * Builds the move tree, then scores the tree using scoreTree or scoreTreeAlphaBeta,
 * depending on the value of useAlphaBeta. The best move is then played in-place on gs,
 * updating its internal board. The best move is broadcasted across ranks so that
 * all ranks have the same move.
 * 
 * @param gs a GameState object with the current board position
 * @param useAlphaBeta a boolean indicating whether to use alpha-beta pruning
*/
void ChessEngine::playBestMove(GameState &gs, bool useAlphaBeta) {
  //Build the move tree
  MoveNode root;
  buildTree(gs, root);

  //Init bestMove
  MoveNode localBestMove;
  double localBestScore = !gs.getCurrPlayer() ? -1e6 : 1e6;
  double localTestScore;
  
  // Get local best move
  for (MoveNode& child : root.getChildren()) {
    gs.getBoard().makeMove(child.getMove());
    localTestScore = useAlphaBeta ? scoreTreeAlphaBeta(gs, child, 0, -DBL_MAX, DBL_MAX)
                                  : scoreTree(gs, child, 0);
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
  int* recvMoveBuf = new int[4*_size];

  int sendScoreBuf = localBestScore;
  int* recvScoreBuf = new int[_size];

  int globalBestMoveBuf[4];
  
  MPI_Barrier(MPI_COMM_WORLD);
  MPI_Gather(sendMoveBuf, 4, MPI_INT, recvMoveBuf, 4, MPI_INT, 0, MPI_COMM_WORLD);
  MPI_Gather(&sendScoreBuf, 1, MPI_INT, recvScoreBuf, 1, MPI_INT, 0, MPI_COMM_WORLD);
 
  //Get global best move
  if (_rank == 0) {
    int bestRank = 0;
    double globalBestScore = !gs.getCurrPlayer() ? -1e6 : 1e6;
    for (int i = 0; i < _size; i++) {
      if (!gs.getCurrPlayer() && recvScoreBuf[i] > globalBestScore) {
        bestRank = i;
        globalBestScore = recvScoreBuf[i];
      } else if (gs.getCurrPlayer() && recvScoreBuf[i] < globalBestScore) {
        bestRank = i;
        globalBestScore = recvScoreBuf[i];
      } //if
    } //for

    // Pack global best move to be broadcast
    for (int i = 0; i < 4; i++) {
      globalBestMoveBuf[i] = recvMoveBuf[bestRank*4+i];
    } //for
  } //if
  
  // Broadcast global best move
  MPI_Bcast(globalBestMoveBuf, 4, MPI_INT, 0, MPI_COMM_WORLD);
  
  // Make global best move
  Move globalBestMove = unpackMove(globalBestMoveBuf);

  #pragma omp single
  if (_rank == 0){std::cout << uci::moveToSan(gs.getBoard(), globalBestMove) << "\n";}
  
  gs.getBoard().makeMove(globalBestMove);
} //getBestMove

/**
 * Recursively evaluate a game tree
 * 
 * Recursively evaluates a game tree using a minimax algorithm.
 * The second-to-last layer is parallelized with OpenMP to speed up the calculation
 * of states using scorePosition. The score of the given node mn is returned.
 * Traversal is accomplished by making a move, evaluating the subtree, and unmaking the move.
 * 
 * @param gs a GameState object with the root board position
 * @param mn the current node in the tree
 * @param depth the depth of the current node within the tree
 * @return a double representing the score of the current node
*/
double ChessEngine::scoreTree(GameState &gs, MoveNode& mn, int depth) {
  // Init
  MoveNode bestMove;
  double bestScore = !gs.getCurrPlayer() ? -1e12 : 1e12;
  double testScore;

  // Base case
  if (mn.getChildren().size() == 0 || gs.isGameOver()) {
    return scorePosition(gs);
  } //if
  
  // Parallelize second to last layer
  else if (depth == _maxDepth - 2) {
    std::vector<MoveNode> children = mn.getChildren();
    int child_size = mn.getChildren().size();

    #pragma omp parallel for firstprivate(gs) private (testScore) shared(bestScore, bestMove) schedule(static)
    for (int i = 0; i < child_size; i++) {
      MoveNode& child = children[i];
      gs.getBoard().makeMove(child.getMove());
      testScore = scoreTree(gs, child, depth + 1);
      gs.unmakeMove(child.getMove());

      // Adjust score to prefer earlier checkmates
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
      } //omp critical
    } //for
  } //if
  
  // Serial tree search on other layers
  else {
    for (MoveNode& child : mn.getChildren()) {
      gs.getBoard().makeMove(child.getMove());
      testScore = scoreTree(gs, child, depth + 1);
      gs.unmakeMove(child.getMove());

      // Adjust score to prefer earlier checkmates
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

/**
 * Recursively evaluate a game tree with alpha beta pruning
 * 
 * Recursively evaluates a game tree using a minimax algorithm with alpha beta pruning.
 * The second-to-last layer is parallelized with OpenMP to speed up the calculation
 * of states using scorePosition. The score of the given node mn is returned.
 * Traversal is accomplished by making a move, evaluating the subtree, and unmaking the move.
 * 
 * @param gs a GameState object with the root board position
 * @param mn the current node in the tree
 * @param depth the depth of the current node within the tree
 * @param alpha the alpha value for alpha-beta pruning
 * @param beta the beta value for alpha-beta pruning
 * @return a double representing the score of the current node
*/
double ChessEngine::scoreTreeAlphaBeta(GameState &gs, MoveNode& mn, int depth, double alpha, double beta) {
  // Init
  MoveNode bestMove;
  double bestScore = !gs.getCurrPlayer() ? -1e12 : 1e12;
  double testScore;
  bool pruneFlag;

  // Base case
  if (mn.getChildren().size() == 0 || gs.isGameOver()) {
    return scorePosition(gs);
  } //if
  
  // Parallelize second to last layer
  else if (depth == _maxDepth-2) {
    std::vector<MoveNode> children = mn.getChildren();
    size_t child_size = mn.getChildren().size();

    #pragma omp parallel for firstprivate(gs) private (testScore) shared(bestScore, bestMove, pruneFlag) schedule(static)
    for (size_t i = 0; i < child_size; i++) {
      if (!pruneFlag) {
        MoveNode& child = children[i];
        gs.getBoard().makeMove(child.getMove());
        testScore = scoreTreeAlphaBeta(gs, child, depth + 1, alpha, beta);
        gs.unmakeMove(child.getMove());

        // Adjust score to prefer earlier checkmates
        if (testScore == 100000) {
          testScore -= depth;
        } else if (testScore == -100000) {
          testScore += depth;
        } //if

        // update best move
        #pragma omp critical
        {
          if (gs.getCurrPlayer() == 0 && testScore > bestScore) {
            bestScore = testScore;
            bestMove = child;
            alpha = std::max(alpha, bestScore);
          } else if (gs.getCurrPlayer() == 1 && testScore < bestScore) {
            bestScore = testScore;
            bestMove = child;
            beta = std::min(beta, bestScore);
          } //if
        }

        // pruning condition
        if (beta <= alpha || alpha == 100000 || beta == -100000) pruneFlag = true;
      } //if
    } //for
  } //if
  
  // Serial tree search on other layers
  else {
    for (MoveNode& child : mn.getChildren()) { 
      gs.getBoard().makeMove(child.getMove());
      testScore = scoreTreeAlphaBeta(gs, child, depth + 1, alpha, beta);
      gs.unmakeMove(child.getMove());

      // Adjust score to prefer earlier checkmates
      if (testScore == 100000) {
        testScore -= depth;
      } else if (testScore == -100000) {
        testScore += depth;
      } //if

      // update best move
      if (gs.getCurrPlayer() == 0 && testScore > bestScore) {
        bestScore = testScore;
        bestMove = child;
        alpha = std::max(alpha, bestScore);
      } else if (gs.getCurrPlayer() == 1 && testScore < bestScore) {
        bestScore = testScore;
        bestMove = child;
        beta = std::min(beta, bestScore);
      } //if

      // pruning condition
      if (beta <= alpha || alpha == 100000 || beta == -100000) break;
    } //for
  } //if

  return bestScore;
} //scoreTreeAlphaBeta
/* ===== END GAME TREE ===== */


/* ===== MPI HELPER ===== */
/**
 * Assign start and end indices of some number of children to a process
 * @param numChildren the number of children to partition
 * @return a pair of integers representing the start and end indices
*/
std::pair<int,int> ChessEngine::getProcessIndices(int numChildren) {
  int start, end;
  int quot = numChildren/_size;
  
  // Number of children is greater than procesors
  if (quot > 0) {
    start = _rank * quot;
    end = start + quot - 1; 

    const int rem = numChildren % _size;
    if (_rank < rem) {
        start += _rank;
        end += _rank + 1;
    } else {
        start += rem;
        end += rem; 
    } //if
  } //if

  // Number of children is smaller than number of processors
  else {
    if (_rank < numChildren) {
      start = _rank;
      end = _rank;
    } else {
      start = 0;
      end = -1;
    } //if
  } //else

  return std::pair<int, int> {start,end};
} //getProcessIndices

/**
 * Pack a Move object into an array of integers for MPI sending
 * @param move a Move object
 * @return an array of integers representing the Move object
*/
int* ChessEngine::packMove(Move move) {
  int* buf = new int[4];
  buf[0] = move.typeOf();
  buf[1] = move.from().index();
  buf[2] = move.to().index();
  buf[3] = move.promotionType();
  return buf;
} //packMove

/**
 * Unpack an array of integers into a Move object
 * @param buf an array of integers representing a Move object
 * @return a Move object
*/
Move ChessEngine::unpackMove(const int buf[]) {
  switch (buf[0]) {
    case Move::NULL_MOVE:
      return Move().make<Move::NULL_MOVE>(Square(buf[1]), Square(buf[2]), PieceType::underlying(buf[3]));
      break;
    case Move::NORMAL:
      return Move().make<Move::NORMAL>(Square(buf[1]), Square(buf[2]), PieceType::underlying(buf[3]));
      break;
    case Move::PROMOTION:
      return Move().make<Move::PROMOTION>(Square(buf[1]), Square(buf[2]), PieceType::underlying(buf[3]));
      break;
    case Move::ENPASSANT:
      return Move().make<Move::ENPASSANT>(Square(buf[1]), Square(buf[2]), PieceType::underlying(buf[3]));
      break;
    case Move::CASTLING:
      return Move().make<Move::CASTLING>(Square(buf[1]), Square(buf[2]), PieceType::underlying(buf[3]));
      break;
  } //switch

  return Move();      
} //unpackMove
/* ===== END MPI HELPER ===== */
