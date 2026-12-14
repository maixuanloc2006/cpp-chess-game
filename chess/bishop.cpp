#include "bishop.hh"
#include <algorithm>
#include <vector>

Bishop::Bishop(ChessColor col) : ChessPiece(col, BISHOP, "bishop") {}

set<Coord> Bishop::get_allowed_moves(const ChessBoard &board) const {
    set<Coord> moves;
    auto [row, col] = get_position();

    // Check all four diagonal directions
    const vector<pair<int, int>> directions = {{1,1}, {1,-1}, {-1,1}, {-1,-1}};

    for (auto [dr, dc] : directions) {
        for (int i = 1; i < BOARD_SIZE; ++i) {
            Coord target{row + i*dr, col + i*dc};

            if (!board.coord_in_bounds(target)) break;

            auto piece = board.get_piece_at(target);
            if (piece == nullptr) {
                moves.insert(target);
            } else {
                if (piece->get_color() != get_color()) {
                    moves.insert(target);
                }
                break; // Blocked by any piece
            }
        }
    }

    return moves;
}
