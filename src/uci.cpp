#include "../core/move.hpp"

#include <vector>
#include <stdexcept>

namespace uci{

move_t from_uci(const std::string& s, std::vector<move_t>& legal_moves) {
    for (const move_t& m : legal_moves)
        if (to_uci(m) == s) return m;
    throw std::runtime_error("Illegal move: " + s);
}

std::string to_uci(const move_t &m) {
    std::string s;
    s += char('a' + m.from() % 8);
    s += char('1' + m.from() / 8);
    s += char('a' + m.to() % 8);
    s += char ('1' + m.to() / 8);
    if (m.promotion() == type_t::QUEEN) {
        s += 'q';
    }
    else if ( m.promotion() == type_t::ROOK ) {
        s += 'r';
    }
    else if ( m.promotion() == type_t::BISHOP) {
        s += 'b';
    }
    else if ( m.promotion() == type_t::KNIGHT) {
        s += 'n';
    }
    return s;
}

}; //namespace uci