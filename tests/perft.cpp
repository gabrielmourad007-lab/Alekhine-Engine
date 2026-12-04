#include "core/board.hpp"
#include <iostream>

long long perft(board_t& board, int depth) {
    if (depth == 0)
        return 1;
    long long nodes = 0;
    for (const move_t& m : board.legal_moves()) {
        board.apply_move(m);
        nodes += perft(board, depth - 1);
        board.rewind_move();
    }
    return nodes;
}

int main() {
    const long long expected[] = {20, 400, 8902, 197281, 4865609};
    bool ok = true;
    for (int depth = 1; depth <= 5; depth++) {
        board_t board;
        long long got = perft(board, depth);
        std::cout << "depth " << depth << ": " << got << " (expected " << expected[depth - 1] << ")";
        if (got == expected[depth - 1]) {
            std::cout << " OK\n";
        } else {
            std::cout << " FAIL\n";
            ok = false;
        }
    }
    return ok ? 0 : 1;
}