#include <iostream>
#include "ExternalPlayer.h"

ExternalPlayer::ExternalPlayer() {
}

ExternalPlayer::~ExternalPlayer() {
}

GameState ExternalPlayer::makeMove(GameState game) {
    std::string moveSan;
    std::cout << "Enter move: ";
    std::cin >> moveSan;
    while (true) {
        try {
            Move move = uci::parseSan(game.getBoard(), moveSan);
            game.getBoard().makeMove(move);
            break;
        } catch (std::exception &e) {
            std::cout << "Invalid move. Enter move: ";
            std::cin >> moveSan;
            continue;
        }
    }
    std::cout << std::endl;
    return game;
}