#pragma once

#include "board.h"
#include "pieces.h"
#include "controls.h"
#include <vector>
#include <chrono>
#include <thread>

/// @brief Represents the Tetris game
class Game {
public:
    /// @brief Constructor
    Game();
    /// @brief Runs the main game loop
    void run();

private:
    /// @brief The game board
    Board board;
    /// @brief The controls handler
    Controls controls;
    /// @brief The list of tetromino pieces
    std::vector<Tetromino> tetrominos;
    /// @brief The current tetromino piece
    Tetromino currentPiece;
    /// @brief Flag to indicate if the game is over
    bool gameOver = false;
    /// @brief The player's score
    int score = 0;
    /// @brief Spawns a new tetromino piece
    void spawnPiece();
    /// @brief Updates the game state
    void update();
    /// @brief Renders the current game state
    void render();
};

Game::Game() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    tetrominos = createTetrominoes();
    spawnPiece();
}

void Game::run() {
    while (gameOver == false) {
        update();
        render();
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }

    std::cout << "Game Over!\n";
}

void Game::spawnPiece() {
    currentPiece = getRandomTetromino(tetrominos);
    if (board.checkCollisions(currentPiece, 0, 0)) {
        gameOver = true; // o return false si prefieres
    }
}

void Game::update() { 
    controls.handleInput(currentPiece, board);
    if (!board.checkCollisions(currentPiece, 0, 1)) {
        currentPiece.y += 1;
    } else {
        board.placeTetromino(currentPiece);
        int clearedLines = board.clearLines();
        if (clearedLines > 0) {
            score += clearedLines * 100;
        }
        spawnPiece();
    }
 }

void Game::render() {
    board.drawBoard(currentPiece);
    std::cout << "\nScore: " << score << "\n";
}
