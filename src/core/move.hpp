#ifndef _MOVE_HPP_
#define _MOVE_HPP_

#include "constants.h"
#include <cstdint>
#include <string>

class piece_t;
class board_t;

enum class flag_t : uint8_t { QUIET, DOUBLE_PUSH, CASTLE, EN_PASSANT };


class move_t {
public:
    constexpr move_t() = default;
    constexpr move_t(int from, int to, flag_t flag = flag_t::QUIET, type_t promo = type_t::EMPTY, int from_extra = 0, int to_extra = 0)
        : from_(from), to_(to), flag_(flag), promotion_(promo), from_extra_(from_extra), to_extra_(to_extra) {}

    constexpr int from() const { return from_; }
    constexpr int to() const { return to_; }
    constexpr flag_t flag() const { return flag_; }
    constexpr type_t promotion() const { return promotion_; }
    constexpr int from_extra() const { return from_extra_; }
    constexpr int to_extra() const { return to_extra_; }

private:
    uint8_t from_ = 0, to_ = 0;
    flag_t flag_ = flag_t::QUIET;
    type_t promotion_ = type_t::EMPTY;
    uint8_t from_extra_ = 0, to_extra_ = 0;
    // CASTLE: from_extra = rook origin,  to_extra = rook destination
    // EN_PASSANT: from_extra = square of the captured pawn, to_extra - unused
    // else: both unused
};



class played_move_t : public move_t {
public:
    played_move_t(const move_t& m, const piece_t* captured, uint8_t castling, int ep = -1)
        : move_t(m), captured_(captured), prev_castling_(castling), prev_ep_(ep) {}

    const piece_t* captured() const { return captured_; }
    uint8_t prev_castling() const { return prev_castling_; }
    int prev_ep() const { return prev_ep_; }
private:
    const piece_t* captured_;
    uint8_t prev_castling_; //castling bitmask - state of before the move was made
    int  prev_ep_; //en passent square - to revert the pawn that was there
};


namespace uci{
    move_t from_uci(const std::string& s, board_t &board);
    std::string to_uci(const move_t &m);
}

#endif