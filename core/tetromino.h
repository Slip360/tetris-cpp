#pragma once

/// @brief Constants and structures for Tetris tetromino pieces
const int TETROMINO_SIZE = 4;

/// @brief Represents a tetromino piece in Tetris
struct Tetromino {
    /// @brief The shape of the tetromino represented in a 4x4 grid
    char shape[TETROMINO_SIZE][TETROMINO_SIZE];

    /// @brief The position at the x coordinate on the board
    int x;

    /// @brief The position at the y coordinate on the board
    int y;
};
