#include "random_player.hpp"
#include <stdexcept>

move_t random_player_t::choose_move(board_t &board, const config_t&){
    const auto moves = board.legal_moves();
    if (moves.empty()) throw std::runtime_error("no legal moves");
    std::uniform_int_distribution<size_t> pick(0, moves.size() - 1);
    return moves[pick(rng_)];
}