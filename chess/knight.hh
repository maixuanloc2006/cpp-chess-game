#ifndef KNIGHT_HH
#define KNIGHT_HH

#include "chesspiece.hh"

/**
 * @brief The Knight class
 * The knight moves in an L-shape: two squares in one direction and then one square in a perpendicular direction.
 * It can jump over other pieces, and captures by landing on an enemy piece.
 */


/*
 * Knight class module
 * -------------------
 * Program author
 * Name: Xuan Loc Mai
 * Student number: 152303862
 * UserID: nmloma
 * E-Mail: loc.mai@tuni.fi
 * Feedback language (fi/en): en
 * Description:
 *   This header defines the Knight class, a subclass of ChessPiece,
 *   representing the movement logic for a knight in chess.
 *   Knights move in an L-shape: two squares in one direction and
 *   then one square perpendicular to that.
 *   They can jump over other pieces.
 *   The get_allowed_moves function determines all legal target squares
 *   for a selected knight.
 */

class Knight : public ChessPiece
{
public:

    // Constructor for the Knight class
    // Parameters:
    //   col: The color of the knight (ChessColor)
    // Returns:
    //   None
    // Note:
    //   The constructor initializes the base class ChessPiece with the
    //   color, piece type (KNIGHT), and name ("knight").
    Knight(ChessColor col);


    // Virtual destructor for the Knight class
    // Parameters:
    //  None
    // Returns:
    //  None
    virtual ~Knight() = default;


    // Method to get the allowed moves for the knight
    // Parameters:
    //   board: A reference to the ChessBoard object
    // Returns:
    //   A set of coordinates representing the allowed moves for the knight
    // Note:
    //   The knight moves in an L-shape: two squares in one direction (horizontal or vertical)
    //   and then one square perpendicular to that direction. It can jump over other pieces.
    //   The knight can capture an opponent's piece by landing on its square.
    //   This method checks all 8 possible L-shaped moves from the current position
    //   and adds those that are within board bounds and either empty or occupied
    //   by an opponent's piece.
    virtual set<Coord> get_allowed_moves(ChessBoard const& board) const override;

private:
    void check_move(const ChessBoard &board, const Coord &dest, set<Coord> &moves) const;
};

#endif // KNIGHT_HH
