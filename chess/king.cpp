#include "king.hh"
#include <vector>

King::King(ChessColor col) : ChessPiece(col, KING, "king") {}

set<Coord> King::get_allowed_moves(const ChessBoard &board) const {
    set<Coord> moves;
    auto [row, col] = get_position();

    // All 8 possible directions
    const vector<pair<int, int>> directions = {
        {1,0}, {-1,0}, {0,1}, {0,-1},  // Cardinal
        {1,1}, {1,-1}, {-1,1}, {-1,-1} // Diagonal
    };

    for (auto [dr, dc] : directions) {
        Coord target{row + dr, col + dc};

        if (board.coord_in_bounds(target)) {
            auto piece = board.get_piece_at(target);
            if (piece == nullptr || piece->get_color() != get_color()) {
                moves.insert(target);
            }
        }
    }

    return moves;
}
