#include "mainwindow.hh"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QGraphicsRectItem>
#include <QGraphicsPixmapItem>
#include <QMessageBox>
#include <QMouseEvent>
#include <QDebug>

// Constant for square size
const int SQUARE_SIZE = 60;

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent),
    scene_(nullptr),
    chessBoardView_(nullptr),
    statusLabel_(nullptr),
    restartButton_(nullptr),
    quitButton_(nullptr),
    selectedCoord_(NULL_COORD)
{
    // Start a new game and initialize the internal board state
    chess_.start_game();

    QWidget* centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QHBoxLayout* mainLayout = new QHBoxLayout(centralWidget);

    // Create the scene and view for the chessboard
    scene_ = new QGraphicsScene(this);
    chessBoardView_ = new QGraphicsView(scene_);

    // Set fixed size of the chessboard view: 8x8 squares + 2 px padding
    chessBoardView_->setFixedSize(SQUARE_SIZE * 8 + 2, SQUARE_SIZE * 8 + 2);

    // Enable tracking mouse movement
    chessBoardView_->setMouseTracking(true);
    chessBoardView_->viewport()->installEventFilter(this);
    mainLayout->addWidget(chessBoardView_);

    // Create right-side panel with status label and buttons
    QVBoxLayout* rightPanel = new QVBoxLayout();

    statusLabel_ = new QLabel("White's turn");
    statusLabel_->setAlignment(Qt::AlignCenter);
    statusLabel_->setStyleSheet("font-weight: bold; font-size: 14pt;");
    rightPanel->addWidget(statusLabel_);

    restartButton_ = new QPushButton("Restart Game");
    restartButton_->setMinimumSize(120, 40);
    rightPanel->addWidget(restartButton_);

    quitButton_ = new QPushButton("Quit");
    quitButton_->setMinimumSize(120, 40);
    rightPanel->addWidget(quitButton_);

    rightPanel->addStretch();
    mainLayout->addLayout(rightPanel);

    // Set margins and spacing to ensure clean UI layout
    // 10 to avoid touching window edges
    mainLayout->setContentsMargins(10, 10, 10, 10);
    mainLayout->setSpacing(10);
    rightPanel->setSpacing(20);

    // Connect buttons to their respective slots
    connect(restartButton_, &QPushButton::clicked,
            this, &MainWindow::restartGame);
    connect(quitButton_, &QPushButton::clicked,
            this, &QMainWindow::close);

    setupBoard();
    updateBoard();
}

MainWindow::~MainWindow()
{
    delete scene_;
}


void MainWindow::setupBoard()
{
    scene_->clear();
    highlights_.clear();

    // Draw the 8x8 chessboard grid
    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            QGraphicsRectItem* square = new QGraphicsRectItem(
                col * SQUARE_SIZE, row * SQUARE_SIZE,
                SQUARE_SIZE, SQUARE_SIZE);
            square->setBrush((row + col) % 2 == 0 ?
                                 Qt::black : Qt::white);
            square->setPen(Qt::NoPen); // No borders between squares
            scene_->addItem(square);
        }
    }
}

void MainWindow::updateBoard()
{
    ChessBoard board = chess_.get_board();

    // Remove all piece pixmaps before redrawing
    for (auto item : scene_->items()) {
        if (dynamic_cast<QGraphicsPixmapItem*>(item)) {
            scene_->removeItem(item);
            delete item;
        }
    }

    // Import pieces images on their correct positions
    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            auto piece = board.get_piece_at(row, col);
            if (piece) {
                QString imagePath = getPieceImagePath(piece, row, col);
                QPixmap pixmap;
                if (pixmap.load(imagePath)) {
                    QGraphicsPixmapItem* item = scene_->addPixmap(pixmap);
                    item->setPos(col * SQUARE_SIZE, row * SQUARE_SIZE);
                    item->setScale(SQUARE_SIZE / static_cast<double>(pixmap.width()));
                }
            }
        }
    }

    clearHighlights();
    if (selectedCoord_ != NULL_COORD) {
        highlightMoves(possibleMoves_);
    }
    updateStatus();
}

QString MainWindow::getPieceImagePath(std::shared_ptr<ChessPiece> piece,
                                      int row, int col)
{
    // Image path is based on piece color, name, and square color as
    // in instruction in Pluss
    QString colorPrefix = piece->get_color() == WHITE ? "wt" : "bl";
    QString squareColor = (row + col) % 2 == 0 ? "bl" : "wt";
    return QString(":pieces/%1-%2-on-%3.png")
        .arg(colorPrefix)
        .arg(QString::fromStdString(piece->get_name()))
        .arg(squareColor);
}

void MainWindow::updateStatus()
{
    // Update label text based on game state
    switch (chess_.get_game_state()) {
        case IN_PROGRESS:
            statusLabel_->setText(chess_.get_current_turn() == WHITE ?
                "White's turn" : "Black's turn");
            break;
        case WHITE_WIN:
            statusLabel_->setText("White wins!");
            break;
        case BLACK_WIN:
            statusLabel_->setText("Black wins!");
            break;
    }
}


bool MainWindow::eventFilter(QObject* obj, QEvent* event)
{
    // Intercept mouse press events on the chessboard viewport
    if (obj == chessBoardView_->viewport() && event->type()
            == QEvent::MouseButtonPress) {
        QMouseEvent* mouseEvent = static_cast<QMouseEvent*>(event);

        // Convert mouse click position to scene coordinates
        QPointF scenePos = chessBoardView_->mapToScene(mouseEvent->pos());
        handleSquareClick(scenePos);
        return true; // Event handled
    }
    return QMainWindow::eventFilter(obj, event);
}

void MainWindow::handleSquareClick(QPointF position)
{
    // Ignore clicks if the game has ended
    if (chess_.get_game_state() != IN_PROGRESS) return;

    // Convert pixel position to board coordinates
    int col = static_cast<int>(position.x()) / SQUARE_SIZE;
    int row = static_cast<int>(position.y()) / SQUARE_SIZE;
    Coord clicked = {row, col};

    if (selectedCoord_ == NULL_COORD) {
        // First click: select the piece if it's the player's turn
        auto piece = chess_.get_board().get_piece_at(clicked);
        if (piece && piece->get_color() == chess_.get_current_turn()) {
            selectedCoord_ = clicked;
            possibleMoves_ = piece->get_allowed_moves(chess_.get_board());
            updateBoard();
        }
    } else {
        // Second click: attempt move or select new piece
        if (possibleMoves_.count(clicked)) {
            auto piece = chess_.get_board().get_piece_at(selectedCoord_);
            if (chess_.make_move(piece, clicked)) {
                selectedCoord_ = NULL_COORD;
                possibleMoves_.clear();
                updateBoard();
            }
        } else {
            // Reset selection and reselect another piece
            selectedCoord_ = NULL_COORD;
            possibleMoves_.clear();
            auto piece = chess_.get_board().get_piece_at(clicked);
            if (piece && piece->get_color() == chess_.get_current_turn()) {
                selectedCoord_ = clicked;
                possibleMoves_ = piece->get_allowed_moves(chess_.get_board());
            }
            updateBoard();
        }
    }
}


void MainWindow::highlightMoves(const std::set<Coord>& moves)
{
    // Clear all highlights first
    clearHighlights();

    for (const auto& coord : moves) {
        // Create a green rectangle to highlight a possible move
        QGraphicsRectItem* highlight = new QGraphicsRectItem(
            coord.col * SQUARE_SIZE + 2,
            coord.row * SQUARE_SIZE + 2,
            SQUARE_SIZE - 4,
            SQUARE_SIZE - 4);
        highlight->setPen(QPen(Qt::green, 2));
        highlight->setBrush(Qt::NoBrush);
        scene_->addItem(highlight);
        highlights_.append(highlight);
    }

    if (selectedCoord_ != NULL_COORD) {
        QGraphicsRectItem* selectedHighlight = new QGraphicsRectItem(
            selectedCoord_.col * SQUARE_SIZE + 2,
            selectedCoord_.row * SQUARE_SIZE + 2,
            SQUARE_SIZE - 4,
            SQUARE_SIZE - 4);
        selectedHighlight->setPen(QPen(Qt::blue, 2));
        selectedHighlight->setBrush(Qt::NoBrush);
        scene_->addItem(selectedHighlight);
        highlights_.append(selectedHighlight);
    }
}

void MainWindow::clearHighlights()
{
    for (auto highlight : highlights_) {
        // Remove each highlight item from the scene and delete it to free memory
        scene_->removeItem(highlight);
        // Delete the list
        delete highlight;
    }
    highlights_.clear();
}


void MainWindow::restartGame()
{
    // Start a new game using the chess logic
    chess_.start_game();

    // Clear any selected pieces or highlighted moves
    selectedCoord_ = NULL_COORD;
    possibleMoves_.clear();

    // Redraw the board with fresh pieces
    clearHighlights();
    updateBoard();
}
