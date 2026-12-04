#include "player.hpp"

class random_player_t : player_t{
public:
    random_player_t() = default;
    ~random_player_t() = default;
    move_t choose_move(board_t &board, const config_t &config) override;
};