#ifndef QUEEN_HH
#define QUEEN_HH

#include "rook.hh"

/**
 * @brief The Queen class
 * The queen moves any number of squares vertically, horizontally, or diagonally
 * through unoccupied squares. The queen captures by moving to the square occupied
 * by an enemy piece.
 */


/*
 * Queen class module
 * ------------------
 * Program author
 * Name: Xuan Loc Mai
 * Student number: 152303862
 * UserID: nmloma
 * E-Mail: loc.mai@tuni.fi
 * Feedback language (fi/en): en
 * Description:
 *   This header defines the Queen class, a subclass of ChessPiece,
 *   representing the movement logic for a queen in chess.
 *   Queens combine the power of rooks and bishops,
 *   moving diagonally, horizontally, and vertically.
 *   The get_allowed_moves function checks all eight directions
 *   and collects all reachable squares.
 */

class Queen : public ChessPiece
{
public:

    // Constructor for the Queen class
    // Parameters:
    //   col: The color of the queen (ChessColor)
    // Returns:
    //   None
    // Note:
    //   The constructor initializes the base class ChessPiece with the
    //   color, piece type (QUEEN), and name ("queen").
    Queen(ChessColor col);

    // Virtual destructor for the Queen class
    // Parameters:
    //  None
    // Returns:
    //  None
    virtual ~Queen() = default;


    // Method to get the allowed moves for the queen
    // Parameters:
    //   board: A reference to the ChessBoard object
    // Returns:
    //   A set of coordinates representing the allowed moves for the queen
    // Note:
    //   The queen can move any number of squares in a straight line — vertically,
    //   horizontally, or diagonally — until it reaches the edge of the board
    //   or encounters another piece.
    //   If the queen encounters an opponent's piece, it can capture it by moving
    //   to its square. The movement stops after hitting any piece (friendly or opponent).
    //   This method checks all 8 directions from the queen's position and adds
    //   valid moves to the set, stopping at the first occupied square in each direction.
    virtual set<Coord> get_allowed_moves(ChessBoard const& board) const override;

private:

};

#endif // QUEEN_HH
