#include "rook.hh"
#include <algorithm>
#include <vector>

Rook::Rook(ChessColor col) : ChessPiece(col, ROOK, "rook") {}

set<Coord> Rook::get_allowed_moves(const ChessBoard &board) const {
    set<Coord> moves;
    auto [row, col] = get_position();

    // Check horizontal and vertical directions
    const vector<pair<int, int>> directions = {{1,0}, {-1,0}, {0,1}, {0,-1}};

    for (auto [dr, dc] : directions) {
        for (int i = 1; i < BOARD_SIZE; ++i) {
            Coord target{row + i*dr, col + i*dc};

            if (!board.coord_in_bounds(target)) break;

            auto piece = board.get_piece_at(target);
            if (piece == nullptr) {
                moves.insert(target);
            } else {
                if (piece->get_color() != get_color()) {
                    moves.insert(target); // Capture
                }
                break; // Blocked by any piece
            }
        }
    }

    return moves;
}
