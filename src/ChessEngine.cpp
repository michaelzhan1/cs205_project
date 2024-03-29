#include "ChessEngine.h"
#include <iostream>

ChessEngine::ChessEngine() {
    depth_ = 3;
    state_ = GameState();
    std::cout << "Engine born with default depth " << depth_ << std::endl;
}

ChessEngine::ChessEngine(int depth) {
    depth_ = depth;
    state_ = GameState();
    std::cout << "Engine born with depth " << depth_ << std::endl;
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