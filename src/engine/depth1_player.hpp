#ifndef _DEPTH1_PLAYER_HPP_
#define _DEPTH1_PLAYER_HPP_

#include "player.hpp"

class depth1_player_t : public player_t{
public:
    move_t choose_move(board_t &board, const config_t &config) override;
};

#endif