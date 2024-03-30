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

GameState ChessEngine::getState() {
    return state_;
}

void ChessEngine::setState(GameState state) {
    state_ = state;
}

void ChessEngine::compChildren(GameState game) {
    // Alex's code
    // maybe return early if a state has already comped children? moves in the future won't change
    Movelist moves;
    movegen::legalmoves(moves, game.getBoard());

    std::vector <GameState> children;

    for (const auto &move : moves) {
      /*
      GameState newChild = GameState(game);
        newChild.board.makeMove(move);
        newChild.setParent(game);
        children.push_back(newChild);
      */
    }
    //game.setChildren(children);

}

double ChessEngine::scorePosition(GameState game) {
    // naive score position that counts material
    int pawn = 1;
    int knight = 3;
    int bishop = 3;
    int rook = 5;
    int queen = 9;

    double whiteScore = 0;
    double blackScore = 0;

    std::vector<std::vector<char>> board = game.getBoardArray();
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            // ISSUE: may need to change uppercase and lowercase
            switch (board[i][j]) {
                case 'P':
                    whiteScore += pawn;
                    break;
                case 'N':
                    whiteScore += knight;
                    break;
                case 'B':
                    whiteScore += bishop;
                    break;
                case 'R':
                    whiteScore += rook;
                    break;
                case 'Q':
                    whiteScore += queen;
                    break;
                case 'p':
                    blackScore += pawn;
                    break;
                case 'n':
                    blackScore += knight;
                    break;
                case 'b':
                    blackScore += bishop;
                    break;
                case 'r':
                    blackScore += rook;
                    break;
                case 'q':
                    blackScore += queen;
                    break;
                default:
                    break;
            }
        }
    }
    return whiteScore - blackScore;
}

GameState ChessEngine::eval() {
    compChildren(state_);
    GameState bestState;
    double bestScore;
    double testScore;
    for (auto child : state_.getChildren()) {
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

double ChessEngine::evalHelper_(GameState curr, int currDepth, int currPlayer){
    // base case: at a leaf node, return score of the leaf node
    if (currDepth >= depth_) {
        return scorePosition(curr);
    }

    // compute children
    compChildren(curr);


    double bestScore = currPlayer == 0 ? -DBL_MAX : DBL_MAX;
    double testScore;

    for (auto child : curr.getChildren()) {
        testScore = evalHelper_(child, currDepth + 1, 1 - currPlayer);
        if (currPlayer == 0) {
            bestScore = std::max(bestScore, testScore);
        } else {
            bestScore = std::min(bestScore, testScore);
        }
    }

    return bestScore;
}
