#include "random_player.hpp"
#include <random>
#include <chrono>

move_t random_player_t::choose_move(board_t &board, const config_t &config){
    auto legal_moves = board.legal_moves();
    srand(time(NULL));
    return legal_moves[rand() % legal_moves.size()];
}