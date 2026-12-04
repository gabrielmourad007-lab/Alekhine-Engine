#ifndef _BOARD_HPP_
#define _BOARD_HPP_

#include "constants.h"
#include "piece.hpp"
#include "move.hpp"

#include <stdexcept>
#include <string>
#include <vector>
#include <stack>

constexpr int square_count = 64;
constexpr int file_of(int sq) { return sq % 8; }
constexpr int rank_of(int sq) { return sq / 8; }
constexpr int square_index(int file, int rank) { return rank * 8 + file; }
constexpr bool is_valid_square(int sq) { return sq >= 0 && sq < square_count; }

class board_t {
public:

    std::vector<const piece_t*> squares;
    std::stack<played_move_t> history;
    color_t side_to_move = color_t::WHITE;
    uint8_t castling = 0b1111; // WK=1, WQ=2, BK=4, BQ=8
    int ep_square = -1;
    int since_last_capture = 0;

    board_t();

    void set_starting_position();
    std::string to_string() const;

    void apply_move(const move_t &m);
    void rewind_move();

    std::vector<move_t> pseudo_legal_moves() const;
    std::vector<move_t> pseudo_legal_moves_piece(int sq) const;
    bool is_legal(const move_t& m);
    std::vector<move_t> legal_moves();
    std::vector<move_t> legal_moves_piece(int sq);
    std::vector<int> attacking_pieces(int sq, color_t by) const;
    bool is_square_attacked(int sq, color_t by) const;
    color_t opposite(color_t c);
    void update_castling(const move_t &m);
    bool can_castle(color_t c, bool kingside) const;
    int find_king(color_t color) const;
};
#endif
