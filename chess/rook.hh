#ifndef ROOK_HH
#define ROOK_HH

#include "chesspiece.hh"

/**
 * @brief The Rook class
 * The rook moves horizontally or vertically, through any number of unoccupied squares
 * until it meets an edge or another piece, which it can capture if it is an enemy piece.
 */


/*
 * Rook class module
 * -----------------
 * Program author
 * Name: Xuan Loc Mai
 * Student number: 152303862
 * UserID: nmloma
 * E-Mail: loc.mai@tuni.fi
 * Feedback language (fi/en): en
 * Description:
 *   This header defines the Rook class, a subclass of ChessPiece,
 *   representing the movement logic for a rook in chess.
 *   Rooks move horizontally and vertically any number of unoccupied squares.
 *   The get_allowed_moves function computes all valid linear moves
 *   until a piece or the edge of the board is encountered.
 */

class Rook : public ChessPiece
{
public:

    // Constructor for the Rook class
    // Parameters:
    //   col: The color of the rook (ChessColor)
    // Returns:
    //   None
    // Note:
    //   The constructor initializes the base class ChessPiece with the
    //   color, piece type (ROOK), and name ("rook").
    Rook(ChessColor col);

    // Virtual destructor for the Rook class
    // Parameters:
    //  None
    // Returns:
    //  None
    virtual ~Rook() = default;


    // Method to get the allowed moves for the rook
    // Parameters:
    //   board: A reference to the ChessBoard object
    // Returns:
    //   A set of coordinates representing the allowed moves for the rook
    // Note:
    //   The rook can move any number of squares vertically or horizontally
    //   until it reaches the edge of the board or encounters another piece.
    //   If it encounters an opponent's piece, it can capture it by moving to its square.
    //   The movement stops after hitting any piece (friendly or opponent).
    //   This method checks all 4 straight-line directions (up, down, left, right)
    //   from the rook's position and adds valid moves to the set accordingly.
    virtual set<Coord> get_allowed_moves(ChessBoard const& board) const override;

private:

};

#endif // ROOK_HH
