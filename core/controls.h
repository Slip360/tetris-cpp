#pragma once

#ifdef _WIN32
#include <conio.h>
#else
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#endif

#include "tetromino.h"
#include "board.h"

/// @brief Handles user input for controlling the tetromino pieces
class Controls {
    public:
    /// @brief Constructor
    Controls();
    /// @brief Handles user input for the current tetromino piece
    /// @param currentPiece The current tetromino piece
    /// @param gameBoard The game board
    void handleInput(Tetromino& currentPiece, Board& gameBoard);
    private:
    /// @brief Rotates the tetromino clockwise
    /// @param piece The tetromino to rotate
    void rotateClockwise(Tetromino& piece);
    /// @brief Processes a key press event
    /// @param ch The character representing the key press
    /// @param currentPiece The current tetromino piece
    /// @param gameBoard The game board
    void processKeyPress(char ch, Tetromino& currentPiece, Board& gameBoard);
};

Controls::Controls() {}

void Controls::handleInput(Tetromino& currentPiece, Board& gameBoard) {
#ifdef _WIN32
    if (_kbhit()) {
        char ch = _getch();
        processKeyPress(ch, currentPiece, gameBoard);
    }
#else
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int oldf = fcntl(STDIN_FILENO, F_GETFL);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    char ch;
    if (read(STDIN_FILENO, &ch, 1) > 0) {
        processKeyPress(ch, currentPiece, gameBoard);
    }
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
#endif
}

void Controls::rotateClockwise(Tetromino& piece) {
    char temp[TETROMINO_SIZE][TETROMINO_SIZE];
    for (int i = 0; i < TETROMINO_SIZE; ++i) {
        for (int j = 0; j < TETROMINO_SIZE; ++j) {
            temp[j][TETROMINO_SIZE - 1 - i] = piece.shape[i][j];
        }
    }
    for (int i = 0; i < TETROMINO_SIZE; ++i) {
        for (int j = 0; j < TETROMINO_SIZE; ++j) {
            piece.shape[i][j] = temp[i][j];
        }
    }
}

void Controls::processKeyPress(char ch, Tetromino& currentPiece, Board& gameBoard) {
    if (ch == 'a') {
        if (!gameBoard.checkCollisions(currentPiece, -1, 0))
            currentPiece.x -= 1;
    } else if (ch == 'd') {
        if (!gameBoard.checkCollisions(currentPiece, 1, 0))
            currentPiece.x += 1;
    } else if (ch == 's') {
        if (!gameBoard.checkCollisions(currentPiece, 0, 1))
            currentPiece.y += 1;
    } else if (ch == 'w') {
        Tetromino rotatedPiece = currentPiece;
        rotateClockwise(rotatedPiece);
        if (!gameBoard.checkCollisions(rotatedPiece, 0, 0))
            currentPiece = rotatedPiece;
    } else if (ch == ' ') {
        while (!gameBoard.checkCollisions(currentPiece, 0, 1)) {
            currentPiece.y += 1;
        }
    }
}
