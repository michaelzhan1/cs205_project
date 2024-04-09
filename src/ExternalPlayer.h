#include "GameState.h"
#include "chess-library-master/include/chess.hpp"

using namespace chess;

// ===== ExternalPlayer =====
// Currently allows for manual input of SAN move
class ExternalPlayer
{
    public:
        ExternalPlayer();
        ~ExternalPlayer();
    
        GameState makeMove(GameState game);
};