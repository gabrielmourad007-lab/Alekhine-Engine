#include "board.hpp"

#include <cctype>
#include <cstdlib>
#include <string_view>

namespace {

    const piece_t* get_piece(color_t color, type_t type) {
      static const pawn_t   wp{color_t::WHITE}, bp{color_t::BLACK};
      static const knight_t wn{color_t::WHITE}, bn{color_t::BLACK};
      static const bishop_t wb{color_t::WHITE}, bb{color_t::BLACK};
      static const rook_t   wr{color_t::WHITE}, br{color_t::BLACK};
      static const queen_t  wq{color_t::WHITE}, bq{color_t::BLACK};
      static const king_t   wk{color_t::WHITE}, bk{color_t::BLACK};

      static const piece_t* const white[] = {nullptr, &wp, &wn, &wb, &wr, &wq, &wk};
      static const piece_t* const black[] = {nullptr, &bp, &bn, &bb, &br, &bq, &bk};
      const auto i = static_cast<int>(type);
      return color == color_t::WHITE ? white[i] : black[i];
    }

    char piece_char(const piece_t* piece) {
        if(piece == nullptr)
          return '.';
        constexpr std::string_view letters = ".PNBRQK";
        const char letter = letters[static_cast<std::size_t>(piece->type)];
        if(piece->color == color_t::BLACK)
          return static_cast<char>(std::tolower(letter));
        return letter;
    }

    const std::vector<uint8_t> castling_mask = []{
        std::vector<uint8_t> a = {};
        for(int i = 0; i < 64; i++) a.push_back(0);
        a[square_index(7,0)] = 0b0001; //WK - rook
        a[square_index(4,0)] = 0b0011; //WKQ - king
        a[square_index(0,0)] = 0b0010; //WQ - rook
        a[square_index(7,7)] = 0b0100; //BK - rook
        a[square_index(4,7)] = 0b1100; //BKQ - king
        a[square_index(0,7)] = 0b1000; //BQ - rook
        return a;
    }();

} // namespace

board_t::board_t()
    : squares(square_count, nullptr),
      side_to_move(color_t::WHITE) {
    set_starting_position();
}

void board_t::set_starting_position() {
    //TODO: import the FEN of the starting position
    squares.assign(square_count, nullptr);

    const type_t back_rank[8]
      = {type_t::ROOK, type_t::KNIGHT, type_t::BISHOP, type_t::QUEEN,
          type_t::KING, type_t::BISHOP, type_t::KNIGHT, type_t::ROOK};

    for(int file = 0; file < 8; ++file) {
      squares[square_index(file, 0)] = get_piece(color_t::WHITE, back_rank[file]);
      squares[square_index(file, 1)] = get_piece(color_t::WHITE, type_t::PAWN);
      squares[square_index(file, 6)] = get_piece(color_t::BLACK, type_t::PAWN);
      squares[square_index(file, 7)] = get_piece(color_t::BLACK, back_rank[file]);
    }

    side_to_move = color_t::WHITE;
    castling = 0b1111;
    ep_square = -1;
    history = {};
    since_last_capture = 0;
}

bool board_t::can_castle(color_t c, bool kingside) const {
    const int bit = (c == color_t::WHITE ? 0 : 2) + (kingside ? 0 : 1);
    return castling & (1 << bit);
}

void board_t::update_castling(const move_t &m){
    castling &= ~castling_mask[m.from()];
    castling &= ~castling_mask[m.to()];
}

void board_t::apply_move(const move_t &m) {
    if(!is_valid_square(m.from()) || !is_valid_square(m.to()))
        throw std::runtime_error("Unable to apply move (invalid square):" + uci::to_uci(m));
    if(squares[m.from()] == nullptr || squares[m.from()]->color != side_to_move)
        throw std::runtime_error("Unable to apply move (invalid piece):" + uci::to_uci(m));

    int capture_sq = m.flag() == flag_t::EN_PASSANT ? m.from_extra() : m.to();
    history.push(played_move_t(m, squares[capture_sq], castling, ep_square));
    if(squares[capture_sq] == nullptr) since_last_capture++;
    else since_last_capture = 0;

    if (m.flag() == flag_t::EN_PASSANT)
        squares[capture_sq] = nullptr;
    if(m.flag() == flag_t::CASTLE){
        squares[m.to_extra()] = squares[m.from_extra()]; //rook from
        squares[m.from_extra()] = nullptr;  //rook to
    }
    update_castling(m);
    //This is the skipped square (opposite color can ep next move)
    ep_square = m.flag() == flag_t::DOUBLE_PUSH ? (m.from() + m.to()) / 2 : -1; 
    

    squares[m.to()] = m.promotion() == type_t::EMPTY ? squares[m.from()] : get_piece(squares[m.from()]->color, m.promotion());
    squares[m.from()] = nullptr;
    side_to_move = opposite(side_to_move);
}

void board_t::rewind_move(){
    if(history.empty())return;
    const played_move_t m = history.top();
    history.pop();

    side_to_move = opposite(side_to_move);

    squares[m.from()] = m.promotion() == type_t::EMPTY ? squares[m.to()] : get_piece(side_to_move, type_t::PAWN);
    squares[m.to()] = nullptr;
    const int capture_sq = m.flag() == flag_t::EN_PASSANT ? m.from_extra() : m.to();
    squares[capture_sq] = m.captured();
    
    if (m.flag() == flag_t::CASTLE) {
        squares[m.from_extra()] = squares[m.to_extra()];
        squares[m.to_extra()] = nullptr;
    }
    castling = m.prev_castling();
    ep_square = m.prev_ep();
}

std::string board_t::to_string() const {
    //TODO: FEN import and export
    std::string text;
    for(int rank = 7; rank >= 0; --rank) {
        text += static_cast<char>('1' + rank);
        text += ' ';
        for(int file = 0; file < 8; ++file) {
            text += piece_char(squares[square_index(file, rank)]);
            text += ' ';
        }
        text += '\n';
    }
    text += "  a b c d e f g h\n";
    return text;
}


std::vector<move_t> board_t::pseudo_legal_moves() const {
    std::vector<move_t> moves;
    for ( int sq = 0; sq < square_count; sq++ ) {
        const piece_t* piece = squares[sq];
        if ( piece == nullptr || piece->color != side_to_move ) 
            continue;
        std::vector<move_t> piece_moves = piece->get_moves(*this, sq);
        moves.insert(moves.end(), piece_moves.begin(), piece_moves.end());
    }
    return moves;
}

std::vector<move_t> board_t::pseudo_legal_moves_piece(int sq) const {
    const piece_t* piece = squares[sq];
    if ( piece == nullptr || piece->color != side_to_move ) 
        return {};
    return piece->get_moves(*this, sq);
}

bool board_t::is_legal(const move_t& m) {
    color_t our_color = side_to_move;
    if (m.flag() == flag_t::CASTLE && (is_square_attacked(m.from(), opposite(our_color)) ||
        is_square_attacked((m.from() + m.to()) / 2, opposite(our_color))))
        return false;
    apply_move(m);
    bool ok = (!is_square_attacked(find_king(our_color), opposite(our_color)));
    rewind_move();
    return ok;
}


std::vector<move_t> board_t::legal_moves(){
    std::vector<move_t> legal_moves;
    for(const move_t& m : pseudo_legal_moves()){
        if(is_legal(m)) legal_moves.push_back(m);
    }
    return legal_moves;
}

std::vector<move_t> board_t::legal_moves_piece(int sq){
    std::vector<move_t> legal_moves;
    for(const move_t& m : pseudo_legal_moves_piece(sq)){
        if(is_legal(m)) legal_moves.push_back(m);
    }
    return legal_moves;
}

color_t board_t::opposite(color_t c) {
    return c == color_t::WHITE ? color_t::BLACK : color_t::WHITE;
}

std::vector<int> board_t::attacking_pieces(int sq, color_t by) const {
    std::vector<int> result = {};
    int r = rank_of(sq);
    int f = file_of(sq);
    for(auto& d : knight_dirs){
        int nr = r + d[1];
        int nf = f + d[0];
        if(nr < 0 || nr >= 8 || nf < 0 || nf >= 8)
            continue;
        int nsq = square_index(nf, nr);
        if(squares[nsq] == nullptr || squares[nsq]->color != by || squares[nsq]->type != type_t::KNIGHT)
            continue;
        result.push_back(nsq);
    }
    for(auto& d : queen_dirs){
        type_t slider = abs(d[0])+abs(d[1]) == 2 ? type_t::BISHOP : type_t::ROOK;
        int nr = r + d[1];
        int nf = f + d[0];
        if(nr < 0 || nr >= 8 || nf < 0 || nf >= 8)
            continue;
        int nsq = square_index(nf, nr);
        if(squares[nsq] != nullptr && squares[nsq]->color == by && squares[nsq]->type == type_t::KING)
            result.push_back(nsq);
        while(nr >= 0 && nr <= 7 && nf >= 0 && nf <= 7){
            int nsq = square_index(nf, nr);
            if(squares[nsq] == nullptr){
                nr += d[1];
                nf += d[0];
                continue;
            }
            if(squares[nsq]->color != by)
                break;
            if(squares[nsq]->type == slider || squares[nsq]->type == type_t::QUEEN)
                result.push_back(nsq);
            break;
        }
    }
    int nr = r + (by == color_t::WHITE ? -1 : 1);
    for(int nf = f-1; nf <= f+1; nf+=2){
        if(nr < 0 || nr >= 8 || nf < 0 || nf >= 8)
            continue;
        int nsq = square_index(nf, nr);
        if(squares[nsq] == nullptr || squares[nsq]->color != by || squares[nsq]->type != type_t::PAWN)
            continue;
        result.push_back(nsq);
    }
    return result;
}

bool board_t::is_square_attacked(int sq, color_t by) const {
    //same as attacking_pieces but faster with early return
    int r = rank_of(sq);
    int f = file_of(sq);
    for(auto& d : knight_dirs){
        int nr = r + d[1];
        int nf = f + d[0];
        if(nr < 0 || nr >= 8 || nf < 0 || nf >= 8)
            continue;
        int nsq = square_index(nf, nr);
        if(squares[nsq] == nullptr || squares[nsq]->color != by || squares[nsq]->type != type_t::KNIGHT)
            continue;
        return true;
    }
    for(auto& d : queen_dirs){
        type_t slider = abs(d[0])+abs(d[1]) == 2 ? type_t::BISHOP : type_t::ROOK;
        int nr = r + d[1];
        int nf = f + d[0];
        if(nr < 0 || nr >= 8 || nf < 0 || nf >= 8)
            continue;
        int nsq = square_index(nf, nr);
        if(squares[nsq] != nullptr && squares[nsq]->color == by && squares[nsq]->type == type_t::KING)
            return true;
        while(nr >= 0 && nr <= 7 && nf >= 0 && nf <= 7){
            int nsq = square_index(nf, nr);
            if(squares[nsq] == nullptr){
                nr += d[1];
                nf += d[0];
                continue;
            }
            if(squares[nsq]->color != by)
                break;
            if(squares[nsq]->type == slider || squares[nsq]->type == type_t::QUEEN)
                return true;
            break;
        }
    }
    int nr = r + (by == color_t::WHITE ? -1 : 1);
    for(int nf = f-1; nf <= f+1; nf+=2){
        if(nr < 0 || nr >= 8 || nf < 0 || nf >= 8)
            continue;
        int nsq = square_index(nf, nr);
        if(squares[nsq] == nullptr || squares[nsq]->color != by || squares[nsq]->type != type_t::PAWN)
            continue;
        return true;
    }
    return false;
}


int board_t::find_king(color_t color) const {
    for (int sq = 0; sq < square_count; ++sq) {
        const piece_t* p = squares[sq];
        if (p && p->color == color && p->type == type_t::KING) return sq;
    }
    throw std::runtime_error("Could not find the king");
}