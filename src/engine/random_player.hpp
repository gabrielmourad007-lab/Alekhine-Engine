#ifndef _RANDOM_PLAYER_HPP_
#define _RANDOM_PLAYER_HPP_
#include <random>
#include "player.hpp"

class random_player_t : public player_t{
public:
    explicit random_player_t(uint32_t seed = std::random_device{}()) : rng_(seed) {}
    move_t choose_move(board_t &board, const config_t &config) override;
private:
    std::mt19937 rng_;
};

#endif