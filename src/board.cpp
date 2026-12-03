#include "board.h"

#include <cctype>
#include <string_view>

namespace {

  const piece_t* get_piece(color_t color, type_t type) {
    static const pawn_t wp {color_t::WHITE}, bp {color_t::BLACK};
    static const knight_t wn {color_t::WHITE}, bn {color_t::BLACK};
    static const bishop_t wb {color_t::WHITE}, bb {color_t::BLACK};
    static const rook_t wr {color_t::WHITE}, br {color_t::BLACK};
    static const queen_t wq {color_t::WHITE}, bq {color_t::BLACK};
    static const king_t wk {color_t::WHITE}, bk {color_t::BLACK};

    const bool white = (color == color_t::WHITE);
    switch(type) {
      case type_t::PAWN: {
        return white ? (const piece_t*)&wp : &bp;
      }
      case type_t::KNIGHT: {
        return white ? (const piece_t*)&wn : &bn;
      }
      case type_t::BISHOP: {
        return white ? (const piece_t*)&wb : &bb;
      }
      case type_t::ROOK: {
        return white ? (const piece_t*)&wr : &br;
      }
      case type_t::QUEEN: {
        return white ? (const piece_t*)&wq : &bq;
      }
      case type_t::KING: {
        return white ? (const piece_t*)&wk : &bk;
      }
      default: return nullptr;
    }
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

} // namespace

board_t::board_t()
  : squares(square_count, nullptr),
    side_to_move(color_t::WHITE) {
  set_starting_position();
}

void board_t::set_starting_position() {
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
  white_can_castle_kingside = true;
  white_can_castle_queenside = true;
  black_can_castle_kingside = true;
  black_can_castle_queenside = true;
}

void board_t::update_castling_rights(const move_t &m) {
  if(m.from == 4 || m.to == 4) {
    white_can_castle_kingside = false;
    white_can_castle_queenside = false;
  }
  if(m.from == 60 || m.to == 60) {
    black_can_castle_kingside = false;
    black_can_castle_queenside = false;
  }
  if(m.from == 7 || m.to == 7)
    white_can_castle_kingside = false;
  if(m.from == 0 || m.to == 0)
    white_can_castle_queenside = false;
  if(m.from == 63 || m.to == 63)
    black_can_castle_kingside = false;
  if(m.from == 56 || m.to == 56)
    black_can_castle_queenside = false;
}
bool board_t::apply_move(const move_t &m) {
  if(!is_valid_square(m.from) || !is_valid_square(m.to))
    return false;

  const piece_t* moving = squares[m.from];
  if(moving == nullptr || moving->color != side_to_move)
    return false;

  if(m.promotion != type_t::EMPTY)                 
    moving = get_piece(moving->color, m.promotion);
  if(moving->type == type_t::KING && (m.to - m.from == 2 || m.from - m.to == 2)) {
    const int rook_from = m.to > m.from ? m.from + 3 : m.from - 4;
    const int rook_to = m.to > m.from ? m.from + 1 : m.from - 1;
    squares[rook_to] = squares[rook_from];
    squares[rook_from] = nullptr;
  }
  update_castling_rights(m);
  squares[m.to] = moving;
  squares[m.from] = nullptr;

  history.push(&m);

  side_to_move
    = side_to_move == color_t::WHITE ? color_t::BLACK : color_t::WHITE;
  return true;
}

void board_t::rewind_move(){
  move_t *last_move = history.top();
  history.pop();
  squares[last_move->from] = squares[last_move->to];
  squares[last_move->to] = last_move->captured;
}

std::string board_t::to_string() const {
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


std::vector<move_t> board_t::pseudo_legal_moves(){
    std::vector<move_t> moves;
    for ( int sq = 0; sq < square_count; sq++ ) {
      const piece_t* piece = squares[sq];
      if ( piece == nullptr || piece->color != side_to_move ) {
        continue;
      }
      std::vector<move_t> piece_moves = piece->get_moves(*this, sq);
      moves.insert(moves.end(), piece_moves.begin(), piece_moves.end());
    }
    return moves;
}

std::vector<move_t> board_t::legal_moves(){
    std::vector<move_t> legal_moves;
    std::vector<move_t> total_moves = pseudo_legal_moves();
    for (int i = 0; i < total_moves.size(); i++){
      move_t *move = &total_moves[i];
      bool move_applied = apply_move(*move);
      int king_sq = find_king(side_to_move);
      if (!is_square_attacked(king_sq)){
        legal_moves.push_back(*move);
      }
      if (move_applied) rewind_move();
    }
    return legal_moves;
}

bool board_t::is_square_attacked(int sq){
  const piece_t *piece = squares[sq];
  color_t attacking_color = piece->color == color_t::WHITE ? color_t::BLACK : color_t::WHITE;
  int rook_dirs[4][2] = {{1,0},{0,1},{-1,0},{0,-1}};
  int bishop_dirs[4][2] = {{1,1},{-1,1},{1,-1},{-1,-1}};
  int pawn_dirs[2][2] = {{1,piece->color == color_t::WHITE ? 1 : -1},{-1,piece->color == color_t::WHITE ? 1 : -1}};
  int knight_dirs[8][2] = {{1,2},{-1,2},{2,1},{-2,1},{1,-2},{-1,-2},{2,-1},{-2,-1}};

  for (int i = 0; i < 4; i++){
    	const int df = rook_dirs[i][0];
			const int dr = rook_dirs[i][1];
			const int file = file_of(sq);
			const int rank = rank_of(sq);
			int next_rank = rank + dr;
			int next_file = file + df;
      while (next_rank >= 0 && next_rank <= 7 && next_file >= 0 && next_file <= 7 ) {
				const int target = square_index(next_file, next_rank);
				const piece_t* p = squares[target];
        if (p != nullptr && p->color != attacking_color)
          break;
				if (p != nullptr && p->color == attacking_color){
					if(p->type == type_t::ROOK || p->type == type_t::QUEEN)
            return true;
				}
				next_rank += dr;
				next_file += df;
			}
  }
  for (int i = 0; i < 4; i++){
    	const int df = bishop_dirs[i][0];
			const int dr = bishop_dirs[i][1];
			const int file = file_of(sq);
			const int rank = rank_of(sq);
			int next_rank = rank + dr;
			int next_file = file + df;
      while (next_rank >= 0 && next_rank <= 7 && next_file >= 0 && next_file <= 7 ) {
				const int target = square_index(next_file, next_rank);
				const piece_t* p = squares[target];
        if (p != nullptr && p->color != attacking_color)
          break;
				if (p != nullptr && p->color == attacking_color){
					if(p->type == type_t::BISHOP || p->type == type_t::QUEEN)
            return true;
				}
				next_rank += dr;
				next_file += df;
			}
  }
  for(int i = 0; i < 4; i++){
    const int df = knight_dirs[i][0];
		const int dr = knight_dirs[i][1];
		const int file = file_of(sq);
		const int rank = rank_of(sq);
		const int next_rank = rank + dr;
		const int next_file = file + df;
		if (next_rank < 0 || next_rank > 7 || next_file < 0 || next_file > 7 ) continue;
		const int target = square_index(next_file, next_rank);
		const piece_t* p = squares[target];
		if ( p != nullptr && p->color == attacking_color){
      if (p->type == type_t::KNIGHT)
        return true;
    }
  }
  for(int i = 0; i < 2; i++){
    const int df = pawn_dirs[i][0];
		const int dr = pawn_dirs[i][1];
		const int file = file_of(sq);
		const int rank = rank_of(sq);
		const int next_rank = rank + dr;
		const int next_file = file + df;
		if (next_rank < 0 || next_rank > 7 || next_file < 0 || next_file > 7 ) continue;
		const int target = square_index(next_file, next_rank);
		const piece_t* p = squares[target];
		if ( p != nullptr && p->color == attacking_color){
      if (p->type == type_t::PAWN)
        return true;
    }
  }
  return false;
}


int board_t::find_king(color_t color){
  for(int i = 0; i < 8; i++){
    for(int j = 0; j < 8; j++){
      int sq = square_index(i,j);
      if(squares[sq]->color == color && squares[sq]->type == type_t::KING)
        return sq;
    }
  }
  throw std::runtime_error("Error: Could not find king");
}