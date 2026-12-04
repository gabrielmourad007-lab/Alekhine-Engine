#include "random_player.hpp"
#include <random>
#include <stdexcept>
#include <ctime>

move_t random_player_t::choose_move(board_t &board, const config_t &config){
    auto legal_moves = board.legal_moves();
    std::default_random_engine generator;
    std::uniform_real_distribution<double> distribution(0, legal_moves.size());
    if (legal_moves.empty()) throw std::runtime_error("no legal moves");
    return legal_moves[(int)distribution(generator)];
}