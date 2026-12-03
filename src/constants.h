#ifndef _CONSTANTS_H_
#define _CONSTANTS_H_

#include <cstdint>

enum class color_t : bool {
    WHITE, BLACK
};

enum class type_t : uint8_t {
    EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING
};

inline constexpr int knight_dirs[8][2] = {{1,2},{-1,2},{2,1},{-2,1},{1,-2},{-1,-2},{2,-1},{-2,-1}};
inline constexpr int king_dirs[8][2] = {{1, 1}, {-1, 1}, {1, -1}, {-1, -1}, {1, 0}, {0, 1}, {-1, 0}, {0, -1}};
inline constexpr int queen_dirs[8][2] = {{1, 1}, {-1, 1}, {1, -1}, {-1, -1}, {1, 0}, {0, 1}, {-1, 0}, {0, -1}};
inline constexpr int rook_dirs[4][2] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}};
inline constexpr int bishop_dirs[4][2] = {{1, 1}, {-1, 1}, {1, -1}, {-1, -1}};

#endif
