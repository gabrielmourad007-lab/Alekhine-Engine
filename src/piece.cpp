#include "piece.h"
#include "board.h"

namespace {
	void add_pawn_move(std::vector<move_t> &moves, int from, int to, int last_rank) {
		if ( rank_of(to) == last_rank ) {
			moves.emplace_back(from, to, type_t::QUEEN);
			moves.emplace_back(from, to, type_t::ROOK);
			moves.emplace_back(from, to, type_t::BISHOP);
			moves.emplace_back(from, to, type_t::KNIGHT);
		} else {
			moves.emplace_back(from, to);
		}
	}

	void add_sliding_moves(std::vector<move_t> &moves, const board_t& board, int sq, color_t color, const int (*dirs)[2], int dir_count) {
		for ( int i = 0; i < dir_count; i++ ) {
			const int df = dirs[i][0];
			const int dr = dirs[i][1];
			const int file = file_of(sq);
			const int rank = rank_of(sq);
			int next_rank = rank + dr;
			int next_file = file + df;
			while (next_rank >= 0 && next_rank <= 7 && next_file >= 0 && next_file <= 7 ) {
				const int target = square_index(next_file, next_rank);
				const piece_t* p = board.squares[target];
				if (p == nullptr) {
					moves.emplace_back(sq, target);
				}
				else {
					if ( p->color != color ) {
						moves.emplace_back(sq, target);
						break;
					}
					break;
				}
				next_rank += dr;
				next_file += df;
			}
		}
	}
}

piece_t::piece_t(color_t color, type_t type)
	: color { color }, type { type } {}

pawn_t::pawn_t(color_t color)
	: piece_t { color, type_t::PAWN } {}

knight_t::knight_t(color_t color)
	: piece_t { color, type_t::KNIGHT } {}

bishop_t::bishop_t(color_t color)
	: piece_t { color, type_t::BISHOP } {}

rook_t::rook_t(color_t color)
	: piece_t { color, type_t::ROOK } {}

queen_t::queen_t(color_t color)
	: piece_t { color, type_t::QUEEN } {}

king_t::king_t(color_t color)
	: piece_t { color, type_t::KING } {}

std::vector<move_t> pawn_t::get_moves(const board_t& board, int sq) const{
	std::vector<move_t> v;

	const int dir = (color == color_t::WHITE) ? 1 : -1;
	const int start_rank = (color == color_t::WHITE) ? 1 : 6;
	const int last_rank = (color == color_t::WHITE) ? 7 : 0;
	const int file = file_of(sq);
	const int rank = rank_of(sq);
	const int next_rank = rank + dir;

	if ( next_rank > 7 || next_rank < 0 ) {
		return {};
	}

	const int one = square_index(file, next_rank);
	if (board.squares[one] == nullptr) {
		add_pawn_move(v, sq, one, last_rank);
		if (rank == start_rank) {
			const int two = square_index(file, rank + 2 * dir);
			if (board.squares[two] == nullptr) {
				add_pawn_move(v, sq, two, last_rank);
			} 
		}
	}

	const int df[2] = {-1, 1};
	for ( const int elem : df ) {
		const int f = file + elem;
		if ( f < 0 or f > 7 ) {
			continue;
		}
		const int target = square_index(f, next_rank);
		const piece_t* p = board.squares[target];
		if ( p != nullptr && p->color != color ) {
			add_pawn_move(v, sq, target, last_rank);
		}
	}

	/// en-pansant is an TODO - not finished
	/*
	move_t last_move;
	if(last_move.promotion == type_t::PAWN) {
		const int last_from = last_move.from;
		const int last_to = last_move.to;

		const int lm_from_file = file_of(last_from);
		const int lm_from_rank = rank_of(last_from);
		const int lm_to_file = file_of(last_to);
		const int lm_to_rank = rank_of(last_to);

		if(abs(lm_to_rank - lm_from_rank) == 2) {
			// the enemy pawn advanced two squares on the previous turn
			if(rank == lm_to_rank && abs(file - lm_to_file) == 1) {
				const int ep_file = lm_to_file;
				const int ep_rank = rank + dir;
				const int ep_target = square_index(ep_file, ep_rank);
				add_pawn_move(v, sq, ep_target, last_rank);
			}
		}
	}
	*/

	return v;
}

std::vector<move_t> knight_t::get_moves(const board_t& board, int sq) const{
	std::vector<move_t> v;

	static constexpr int dir[8][2] = {{1,2},{-1,2},{2,1},{-2,1},
                                    {1,-2},{-1,-2},{2,-1},{-2,-1}};

	for ( auto elem : dir ) {
		const int df = elem[0];
		const int dr = elem[1];
		const int file = file_of(sq);
		const int rank = rank_of(sq);
		const int next_rank = rank + dr;
		const int next_file = file + df;
		if (next_rank < 0 || next_rank > 7 || next_file < 0 || next_file > 7 ) continue;
		const int target = square_index(next_file, next_rank);
		const piece_t* p = board.squares[target];
		if ( p == nullptr || p->color != color ) v.emplace_back(sq, target);
	}

	return v;
}

std::vector<move_t> bishop_t::get_moves(const board_t& board, int sq) const{
	std::vector<move_t> v;

	static constexpr int dir[4][2] = {{1, 1}, {-1, 1}, {1, -1}, {-1, -1}};
	add_sliding_moves(v, board, sq, color, dir, 4);

	return v;
}

std::vector<move_t> rook_t::get_moves(const board_t& board, int sq) const{
	std::vector<move_t> v;
	
	static constexpr int dir[4][2] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}};
	add_sliding_moves(v, board, sq, color, dir, 4);

	return v;
}

std::vector<move_t> queen_t::get_moves(const board_t& board, int sq) const{
	std::vector<move_t> v;

	static constexpr int dir[8][2] = {{1, 1}, {-1, 1}, {1, -1}, {-1, -1}, {1, 0}, {0, 1}, {-1, 0}, {0, -1}};
	add_sliding_moves(v, board, sq, color, dir, 8);

	return v;
}

std::vector<move_t> king_t::get_moves(const board_t& board, int sq) const {
	std::vector<move_t> v;

	static constexpr int dir[4][2] = { {1, 0}, {-1, 0}, {0, 1}, {0, -1}, {1, 1}, {1, -1}, {-1, 1}, {-1, -1} };
	
	const int file = file_of(sq);
	const int rank = rank_of(sq);

	for (auto elem : dir) {
		const int df = elem[0];
		const int dr = elem[1];
		const int next_rank = rank + dr;
		const int next_file = file + df;
		if (next_rank < 0 || next_rank > 7 || next_file < 0 || next_file > 7 ) continue;
		const int target = square_index(next_file, next_rank);
		const piece_t* p = board.squares[target];
		if ( p == nullptr || p->color != color ) v.emplace_back(sq, target);
	}
const int home_rank = (color == color_t::WHITE) ? 0 : 7;
	const int king_square = square_index(4, home_rank);
	const bool can_kingside = (color == color_t::WHITE) ? board.white_can_castle_kingside : board.black_can_castle_kingside;
	const bool can_queenside = (color == color_t::WHITE) ? board.white_can_castle_queenside : board.black_can_castle_queenside;

	if ( sq == king_square ) {
		if ( can_kingside && board.squares[square_index(5, home_rank)] == nullptr && board.squares[square_index(6, home_rank)] == nullptr ) {
			v.emplace_back(sq, square_index(6, home_rank));
		}
		if ( can_queenside && board.squares[square_index(1, home_rank)] == nullptr && board.squares[square_index(2, home_rank)] == nullptr && board.squares[square_index(3, home_rank)] == nullptr ) {
			v.emplace_back(sq, square_index(2, home_rank));
		}
	}


	return v;
}

