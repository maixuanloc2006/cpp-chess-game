#ifndef BISHOP_HH
#define BISHOP_HH

#include "chesspiece.hh"

/**
 * @brief The Bishop class
 * The bishop moves diagonally, through any number of unoccupied squares
 * until it meets an edge or another piece, which it can capture if it is an enemy piece.
 */


/*
 * Bishop class module
 * -------------------
 * Program author
 * Name: Xuan Loc Mai
 * Student number: 152303862
 * UserID: nmloma
 * E-Mail: loc.mai@tuni.fi
 * Feedback language (fi/en): en
 * Description:
 *   This header defines the Bishop class, a subclass of ChessPiece,
 *   representing the movement logic for a bishop in chess.
 *   Bishops move diagonally across the board and may capture enemy
 *   pieces along their path.
 *   There is a function get_allowed_moves that checks all possible moves
 *   of the bishop that is selected.
 */

class Bishop : public ChessPiece
{
public:
    // Constructor for the Bishop class
    // Parameters:
    //   col: The color of the bishop (ChessColor)
    // Returns:
    //   None
    // Note:
    //   The constructor initializes the base class ChessPiece with the
    //   color, piece type (BISHOP), and name ("bishop").
    Bishop(ChessColor col);

    // Virtual destructor for the Bishop class
    // Parameters:
    //  None
    // Returns:
    //  None
    virtual ~Bishop() = default;


    // Method to get the allowed moves for the bishop
    // Parameters:
    //   board: A reference to the ChessBoard object
    // Returns:
    //   A set of coordinates representing the allowed moves for the bishop
    // Note:
    //   The bishop can move diagonally in all four directions until it hits
    //   the edge of the board or another piece. It can capture an opponent's
    //   piece by moving to its square. The method checks all four diagonal
    //   directions and adds the valid moves to the set. If a piece is encountered
    //   in the path, the method checks if it is an opponent's piece and adds
    //   the square to the set for capturing. The method stops checking in that
    //   direction if a piece is encountered, regardless of its color.
    virtual set<Coord> get_allowed_moves(ChessBoard const& board) const override;

private:

};

#endif // BISHOP_HH
