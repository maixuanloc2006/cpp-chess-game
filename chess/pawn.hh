#ifndef PAWN_H
#define PAWN_H

#include "chesspiece.hh"

/**
 * @brief The Pawn class
 * The pawn moves forward (only in the direction of the enemy's side) one square at a time.
 * The first time a pawn is moved from its starting position, it can move forward two squares.
 * The pawn captures by moving forward diagonally one square onto an enemy piece.
 */


/*
 * Pawn class module
 * -----------------
 * Program author
 * Name: Xuan Loc Mai
 * Student number: 152303862
 * UserID: nmloma
 * E-Mail: loc.mai@tuni.fi
 * Feedback language (fi/en): en
 * Description:
 *   This header defines the Pawn class, a subclass of ChessPiece,
 *   representing the movement logic for a pawn in chess.
 *   Pawns move forward one square but capture diagonally.
 *   On their first move, pawns can advance two squares forward.
 *   The get_allowed_moves function handles all these rules and
 *   returns valid target squares for the pawn.
 */

class Pawn : public ChessPiece
{
public:
    // Constructor for the Pawn class
    // Parameters:
    //   col: The color of the pawn (ChessColor)
    // Returns:
    //   None
    // Note:
    //   The constructor initializes the base class ChessPiece with the
    //   color, piece type (PAWN), and name ("pawn").
    Pawn(ChessColor col);

    // Virtual destructor for the Pawn class
    // Parameters:
    //  None
    // Returns:
    //  None
    virtual ~Pawn() = default;


    // Method to get the allowed moves for the pawn
    // Parameters:
    //   board: A reference to the ChessBoard object
    // Returns:
    //   A set of coordinates representing the allowed moves for the pawn
    // Note:
    //   Pawns move forward one square vertically. If it is the pawn's first move,
    //   it can move forward two squares, provided both squares are unoccupied.
    //   Pawns capture diagonally one square forward (left or right).
    //   This method checks the square(s) directly in front for movement,
    //   and the diagonal squares for possible captures of opponent's pieces.
    //   It handles movement direction based on pawn color (e.g., white moves down,
    //   black moves up the board).
    virtual set<Coord> get_allowed_moves(ChessBoard const& board) const override;
};

#endif // PAWN_H
