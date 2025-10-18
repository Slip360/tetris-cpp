#pragma once

#include <iostream>
#include "tetromino.h"

/// @brief The width of the Tetris board
const int BOARD_WIDTH = 10;
/// @brief The height of the Tetris board
const int BOARD_HEIGHT = 20;

/// @brief Represents the Tetris game board
class Board {
public:
    /// @brief Constructor to initialize the board
    Board();
    /// @brief Draw the current state of the board
    void drawBoard();
    /// @brief Draw the current state of the board with the given tetromino
    /// @param piece The tetromino to draw
    void drawBoard(const Tetromino& piece);
    /// @brief Check for collisions between the tetromino and the board
    /// @param piece The tetromino to check
    /// @param dx The change in x position
    /// @param dy The change in y position
    /// @return True if there is a collision, false otherwise
    bool checkCollisions(const Tetromino& piece, int dx, int dy);
    /// @brief Place the tetromino on the board
    /// @param piece The tetromino to place
    void placeTetromino(const Tetromino& piece);
    /// @brief Clear completed lines from the board
    /// @return The number of lines cleared
    int clearLines();
private:
    /// @brief Initialize the board with empty spaces
    void initializeBoard();
    /// @brief The grid representing the board
    char grid[BOARD_HEIGHT][BOARD_WIDTH];
};

Board::Board() {
    initializeBoard();
}

void Board::drawBoard() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
    for (int y = 0; y < BOARD_HEIGHT; ++y) {
        std::cout << "|";
        for (int x = 0; x < BOARD_WIDTH; ++x)
            std::cout << grid[y][x];
        std::cout << "|\n";
    }
    for (int i = 0; i < BOARD_WIDTH + 2; ++i)
        std::cout << "-";
    std::cout << "\n";
}

void Board::drawBoard(const Tetromino& piece) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
    for (int y = 0; y < BOARD_HEIGHT; ++y) {
        std::cout << "|";
        for (int x = 0; x < BOARD_WIDTH; ++x) {
            char cell = grid[y][x];
            // Verifica si la pieza ocupa esta celda
            bool isPieceCell = false;
            for (int i = 0; i < TETROMINO_SIZE; ++i) {
                for (int j = 0; j < TETROMINO_SIZE; ++j) {
                    if (piece.shape[i][j] == 'X') {
                        int px = piece.x + j;
                        int py = piece.y + i;
                        if (py == y && px == x)
                            isPieceCell = true;
                    }
                }
            }
            std::cout << (isPieceCell ? 'X' : cell);
        }
        std::cout << "|\n";
    }
    for (int i = 0; i < BOARD_WIDTH + 2; ++i)
        std::cout << "-";
    std::cout << "\n";
}

bool Board::checkCollisions(const Tetromino& piece, int dx, int dy) {
    for (int i = 0; i < TETROMINO_SIZE; ++i) {
        for (int j = 0; j < TETROMINO_SIZE; ++j) {
            if (piece.shape[i][j] == 'X') {
                int newX = piece.x + j + dx;
                int newY = piece.y + i + dy;
                if (newX < 0 || newX >= BOARD_WIDTH || newY >= BOARD_HEIGHT)
                    return true;
                if (newY >= 0 && grid[newY][newX] == 'X')
                    return true;
            }
        }
    }
    return false;
}

void Board::placeTetromino(const Tetromino& piece) {
    for (int i = 0; i < TETROMINO_SIZE; ++i) {
        for (int j = 0; j < TETROMINO_SIZE; ++j) {
            if (piece.shape[i][j] == 'X') {
                int xPos = piece.x + j;
                int yPos = piece.y + i;
                if (yPos >= 0 && yPos < BOARD_HEIGHT && xPos >= 0 && xPos < BOARD_WIDTH)
                    grid[yPos][xPos] = 'X';
            }
        }
    }
}

int Board::clearLines() {
    int linesCleared = 0;
    for (int y = 0; y < BOARD_HEIGHT; ++y) {
        bool full = true;
        for (int x = 0; x < BOARD_WIDTH; ++x) {
            if (grid[y][x] != 'X') {
                full = false;
                break;
            }
        }
        if (full) {
            ++linesCleared;
            for (int row = y; row > 0; --row)
                for (int col = 0; col < BOARD_WIDTH; ++col)
                    grid[row][col] = grid[row - 1][col];
            for (int col = 0; col < BOARD_WIDTH; ++col)
                grid[0][col] = ' ';
        }
    }
    return linesCleared;
}

void Board::initializeBoard() {
    for (int y = 0; y < BOARD_HEIGHT; ++y) {
        for (int x = 0; x < BOARD_WIDTH; ++x) {
            grid[y][x] = ' ';
        }
    }
}
