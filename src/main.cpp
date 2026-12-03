#include <fstream>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

#include "engine/random_player.hpp"


int main(int argc, char* argv[]){
    std::string historyPath;
    std::string movePath;
    
    for(int i = 0; i+1 < argc; i++){
        const std::string_view arg = argv[i];
        if(arg == "-H"){
            historyPath = argv[++i];
        }
        if(arg == "-m"){
            movePath = argv[++i];
        }
    }
    if(historyPath.empty() || movePath.empty()){
        std::cout<<"usage: ./Alekhine-Engine -H <history-file> -m <move-file>\n";
    }

    std::vector<move_t> history;

    std::string token;
    std::ifstream fin(historyPath);
    std::ofstream fout(movePath);
    if(!fin)
        std::cout<<"Error: cannot open history file\n";
    if(!fout)
        std::cout<<"Error: cannot write to move file\n";
    
    board_t board;

    while(fin>>token){
        board.apply_move(uci::from_uci(token, board));
    }


    random_player_t random_bot = random_player_t();
    const move_t best = random_bot.choose_move(board, config_t{});
    fout<<uci::to_uci(best)<<"\n";
    
    return 0;
}