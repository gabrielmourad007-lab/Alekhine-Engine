#include "depth1_player.hpp"
#include <climits>

int evaluate(board_t &board){
    static constexpr int value[] = {0,100,300,300,500,900,0};//same order as the enum
    int score = 0;
    for(int i = 0; i < 64; i++){
        if(board.squares[i] == nullptr) continue;
        score += (board.squares[i]->color == board.side_to_move) ? 
            value[(uint8_t)board.squares[i]->type] : 
            -value[(uint8_t)board.squares[i]->type];
    }
    return score;
}

move_t depth1_player_t::choose_move(board_t &board, const config_t&){
    std::vector<move_t> moves = board.legal_moves();
    if (moves.empty()) throw std::runtime_error("no legal moves");
    int max_eval = INT_MIN;
    move_t best_move = moves[0];
    for(const move_t &m : moves){
        board.apply_move(m);
        int curr_eval = -evaluate(board);
        if(board.legal_moves().empty())
            if(board.is_square_attacked(board.find_king(board.side_to_move), board.opposite(board.side_to_move)))
                curr_eval = 1e9;
        board.rewind_move();
        if(curr_eval > max_eval){
            max_eval = curr_eval;
            best_move = m;
        }
    }
    return best_move;
}