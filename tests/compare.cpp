#include "../src/engine/random_player.hpp"
#include "../src/engine/depth1_player.hpp"

#include <fstream>
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>



int main(int argc, char* argv[]) {
    const std::string path = (argc > 1) ? argv[1] : "runtime/test.txt";
    std::filesystem::create_directories(std::filesystem::path(path).parent_path());
    std::ofstream out(path);
    if (!out) { std::cerr << "cannot write to " << path << '\n'; return 1; }

    board_t board;

    depth1_player_t depth1_bot;
    random_player_t random_bot;
    player_t *p1 = &depth1_bot;
    player_t *p2 = &random_bot;

    const int total_games = 500;
    int wins = 0;
    int draws = 0;
    int losses = 0;

    for(int i = 0; i < total_games; i++){
        board.set_starting_position();
        bool w = rand()%2==0;
        player_t* white = w ? p1 : p2;
        player_t* black = w ? p2 : p1;
        int k;
        for(k = 0; k < 400; k++){
            color_t us = board.side_to_move;
            player_t* curr = us == color_t::WHITE ? white : black;
            if(board.legal_moves().empty()){
                const bool in_check = board.is_square_attacked(board.find_king(us), board.opposite(us));
                if(!in_check) {draws++; break;}
                if((us == color_t::WHITE) == w) {losses++; break;}
                wins++; break;
            }
            board.apply_move(curr->choose_move(board, config_t{}));
        }
        if(k == 400) draws++;
    }

    out<<"wins: "<<wins<<'\n'<<"draws: "<<draws<<'\n'<<"losses: "<<losses<<'\n';

    std::cout << "Wrote " << path << '\n';
    return 0;
}