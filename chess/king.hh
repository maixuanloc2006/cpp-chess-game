#ifndef KING_HH
#define KING_HH

#include "chesspiece.hh"

/**
 * @brief The King class
 * The king moves one square in any direction, horizontally, vertically, or diagonally.
 */


/*
 * King class module
 * -----------------
 * Program author
 * Name: Xuan Loc Mai
 * Student number: 152303862
 * UserID: nmloma
 * E-Mail: loc.mai@tuni.fi
 * Feedback language (fi/en): en
 * Description:
 *   This header defines the King class, a subclass of ChessPiece,
 *   representing the movement logic for a king in chess.
 *   Kings move one square in any direction.
 *   The get_allowed_moves function determines legal one-step moves
 *   in all directions while avoiding illegal captures.
 */

class King : public ChessPiece
{
public:

    // Constructor for the King class
    // Parameters:
    //   col: The color of the king (ChessColor)
    // Returns:
    //   None
    // Note:
    //   The constructor initializes the base class ChessPiece with the
    //   color, piece type (KING), and name ("king").
    King(ChessColor col);


    // Virtual destructor for the King class
    // Parameters:
    //  None
    // Returns:
    //  None
    virtual ~King() = default;


    // Method to get the allowed moves for the king
    // Parameters:
    //   board: A reference to the ChessBoard object
    // Returns:
    //   A set of coordinates representing the allowed moves for the king
    // Note:
    //   The king can move diagonally, horizontally, and vertically with one square
    //   until it hits
    //   the edge of the board or another piece. It can capture an opponent's
    //   piece by moving to its square. The method checks all possible
    //   directions and adds the valid moves to the set. If a piece is encountered
    //   in the path, the method checks if it is an opponent's piece and adds
    //   the square to the set for capturing.
    virtual set<Coord> get_allowed_moves(ChessBoard const& board) const override;

private:

};

#endif // KING_HH
