#pragma once

#include <vector>
#include <cstdlib>
#include "tetromino.h"

/// @brief Create a list of all tetromino pieces.
/// @return A vector containing all tetromino pieces.
std::vector<Tetromino> createTetrominoes() {
    std::vector<Tetromino> pieces;

    // I-piece
    pieces.push_back({
        {
            {' ', ' ', ' ', ' '},
            {'X', 'X', 'X', 'X'},
            {' ', ' ', ' ', ' '},
            {' ', ' ', ' ', ' '}
        },
        3, 0
    });

    // O-piece
    pieces.push_back({
        {
            {' ', ' ', ' ', ' '},
            {' ', 'X', 'X', ' '},
            {' ', 'X', 'X', ' '},
            {' ', ' ', ' ', ' '}
        },
        4, 0
    });

    // T-piece
    pieces.push_back({
        {
            {' ', ' ', ' ', ' '},
            {'X', 'X', 'X', ' '},
            {' ', 'X', ' ', ' '},
            {' ', ' ', ' ', ' '}
        },
        3, 0
    });

    // S-piece
    pieces.push_back({
        {
            {' ', ' ', ' ', ' '},
            {' ', 'X', 'X', ' '},
            {'X', 'X', ' ', ' '},
            {' ', ' ', ' ', ' '}
        },
        3, 0
    });

    // Z-piece
    pieces.push_back({
        {
            {' ', ' ', ' ', ' '},
            {'X', 'X', ' ', ' '},
            {' ', 'X', 'X', ' '},
            {' ', ' ', ' ', ' '}
        },
        3, 0
    });

    // J-piece
    pieces.push_back({
        {
            {' ', ' ', ' ', ' '},
            {'X', ' ', ' ', ' '},
            {'X', 'X', 'X', ' '},
            {' ', ' ', ' ', ' '}
        },
        3, 0
    });

    // L-piece
    pieces.push_back({
        {
            {' ', ' ', ' ', ' '},
            {' ', ' ', 'X', ' '},
            {'X', 'X', 'X', ' '},
            {' ', ' ', ' ', ' '}
        },
        3, 0
    });

    return pieces;
}

/// @brief Get a random tetromino from the list of pieces
/// @param pieces The list of tetromino pieces
/// @return A random tetromino
Tetromino getRandomTetromino(const std::vector<Tetromino>& pieces) {
    int index = rand() % pieces.size();
    return pieces[index];
}
