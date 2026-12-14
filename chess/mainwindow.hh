#ifndef MAINWINDOW_HH
#define MAINWINDOW_HH

#include <QMainWindow>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QLabel>
#include <QPushButton>
#include <set>
#include "chess.hh"

/*
 * MainWindow class module
 * -----------------------
 * Program author
 * Name: Xuan Loc Mai
 * Student number: 152303862
 * UserID: nmloma
 * E-Mail: loc.mai@tuni.fi
 * Feedback language (fi/en): en
 *
 * Description:
 *   This header defines the MainWindow class, which manages
 *   the main GUI of the chess game.
 *   It sets up and controls the chessboard view, game status display,
 *   and user interaction
 *   through buttons and mouse clicks.
 *   The MainWindow class is responsible for drawing the
 *   board, updating the game state visually, handling player input,
 *   and highlighting
 *   possible moves. It interfaces with the Chess logic to reflect
 *   the current game status.
 */


class MainWindow : public QMainWindow
{
    Q_OBJECT

public:

    // Constructor for the MainWindow class
    // Parameters:
    //   QWidget* parent: The parent widget (default is nullptr)
    // Returns:
    //   None
    // Note:
    //   Initializes the chess game, sets up the UI, and connects
    //   signals and slots
    //   for the buttons and chessboard view
    //   Set up the layout for the main window, including the chessboard
    //   view and buttons. Connects the buttons to their respective slots
    //   for restarting the game and quitting
    //   Sets up the chessboard and updates the initial state of the board
    explicit MainWindow(QWidget *parent = nullptr);


    // Destructor for the MainWindow class
    // Parameters:
    //   None
    // Returns:
    //   None
    // Note:
    //   Cleans up the scene and deletes the chessboard view
    ~MainWindow();

private:
    Chess chess_;
    QGraphicsScene* scene_;
    QGraphicsView* chessBoardView_;
    QLabel* statusLabel_;
    QPushButton* restartButton_;
    QPushButton* quitButton_;
    Coord selectedCoord_;
    std::set<Coord> possibleMoves_;
    QList<QGraphicsItem*> highlights_;


    // Function to set up the chessboard
    // Parameters:
    //   None
    // Returns:
    //   None
    // Note:
    //   Clears the scene and creates the chessboard squares
    //   Sets the colors of the squares based on their position
    //   Adds the squares to the scene
    void setupBoard();


    // Function to update the chessboard
    // Parameters:
    //   None
    // Returns:
    //   None
    // Note:
    //   Clears the scene and redraws the chess pieces based on
    //   the current state of the game
    //   Removes any existing pieces and highlights
    //   Adds the pieces image to the scene based on their position and color
    //   Updates the status label to show whose turn it is
    void updateBoard();


    // Function to update the status label based on the game state
    // Parameters:
    //   None
    // Returns:
    //   None
    // Note:
    //   Updates the status label to show whose turn it is or if the game is over
    //   The game state can be "White's turn", "Black's turn",
    //   "White wins!", or "Black wins!"
    void updateStatus();


    // Function to handle square clicks on the chessboard
    // Parameters:
    //   QPointF position: The position of the click in scene coordinates
    // Returns:
    //   None
    // Note:
    //   Handles the logic for selecting and moving pieces on the chessboard
    //   If a piece is selected, it checks if the clicked square is a valid move
    //   If the move is valid, it makes the move and updates the board
    void handleSquareClick(QPointF position);


    // Function to highlight possible moves for the selected piece
    // Parameters:
    //   const std::set<Coord>& moves: The set of possible moves
    // Returns:
    //   None
    // Note:
    //   Clears any existing highlights and adds new highlights
    //   for the possible moves
    //   Highlights the selected piece with a different color
    //   The highlights are drawn as rectangles on the chessboard
    //   The selected piece is highlighted with a blue rectangle
    //   The possible moves are highlighted with green rectangles
    void highlightMoves(const std::set<Coord>& moves);


    // Function to clear highlights from the chessboard
    // Parameters:
    //   None
    // Returns:
    //   None
    // Note:
    //   Removes all highlights from the chessboard
    //   Deletes the highlight items from the scene and clears the highlights list
    void clearHighlights();


    // Function to restart the game
    // Parameters:
    //   None
    // Returns:
    //   None
    // Note:
    //   Resets the game state and updates the chessboard
    //   Clears the selected coordinates and possible moves
    //   Calls the chess game to start a new game
    void restartGame();


    // Function to get the image path for a chess piece
    // Parameters:
    //   std::shared_ptr<ChessPiece> piece: The chess piece
    //   int row: The row of the piece on the board
    //   int col: The column of the piece on the board
    // Returns:
    //   QString: The image path for the chess piece
    // Note:
    //   Constructs the image path based on the
    //   piece's color, name, and square color
    //   The image path is in the format
    //   ":pieces/{color}-{name}-on-{squareColor}.png"
    //   where color is "wt" for white and "bl" for black,
    //   name is the piece's name,
    QString getPieceImagePath(std::shared_ptr<ChessPiece> piece, int row, int col);

protected:

    // Function to handle mouse events on the chessboard
    // Parameters:
    //   QObject* obj: The object that received the event
    //   QEvent* event: The event that occurred
    // Returns:
    //   bool: true if the event was handled, false otherwise
    // Note:
    //   Filters mouse button press events on the chessboard view
    bool eventFilter(QObject* obj, QEvent* event) override;
};

#endif // MAINWINDOW_HH
