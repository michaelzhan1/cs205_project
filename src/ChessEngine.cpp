#include "ChessEngine.h"
#include <iostream>

GameState(int depth) {
    depth_ = depth;
    std::cout << "Engine Born" << std::endl;
}

~GameState() {
    std::cout << "Engine Killed" << std::endl;
}


GameState getState() // return state of engine
{
    return state_;
}

void setState(GameState newState) // set state of engine
{
    state_ = newState;
}