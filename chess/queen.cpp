#include "queen.hh"
#include "rook.hh"
#include "bishop.hh"
#include <vector>

Queen::Queen(ChessColor col) : ChessPiece(col, QUEEN, "queen") {}

set<Coord> Queen::get_allowed_moves(const ChessBoard &board) const {
    set<Coord> moves;
    auto [row, col] = get_position();

    // Combine rook and bishop movement patterns
    const vector<pair<int, int>> directions = {
        {1,0}, {-1,0}, {0,1}, {0,-1},  // Rook directions
        {1,1}, {1,-1}, {-1,1}, {-1,-1} // Bishop directions
    };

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
