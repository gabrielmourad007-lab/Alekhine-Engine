#ifndef _PLAYER_HPP_
#define _PLAYER_HPP_

#include "../core/board.hpp"

struct config_t{
    int max_depth = 6;
    int time_ms = 3000;
};

class player_t{
public:
    virtual ~player_t() = default;
    virtual move_t choose_move(board_t &board, const config_t &config) = 0;
};

#endif