#pragma once

#include "Player.h"
#include "Board.h"

struct Game {
    Board m_board;
    Player* m_p1;
    Player* m_p2;
    int m_turn;
    int m_winner;
};
