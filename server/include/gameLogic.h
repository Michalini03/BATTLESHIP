#pragma once

/**
 * @brief Calculates the score (number of discs) for a specific player.
 * @param userID The player ID to count (1 or 2).
 * @param board The 8x8 game board.
 * @return The count of discs belonging to userID.
 */
int getScoreForPlayer(int userID, int board[][8]);

/**
 * @brief Determines the final game result.
 * @param board The 8x8 game board.
 * @return 1 if Player 1 wins, 2 if Player 2 wins, 3 for a Draw.
 */
int getWinnerResults(int board[][8]);

/**
 * @brief Checks if the current player has any valid moves available.
 * * Used to detect if a player must pass their turn.
 * @param board The 8x8 game board.
 * @param currentPlayer The ID of the player (1 or 2).
 * @return True if at least one valid move exists.
 */
bool getAvaiableMoves(int board[][8], int currentPlayer);

/**
 * @brief Executes a move: places the disc and flips opponent's pieces.
 * @param x Column index (0-7).
 * @param y Row index (0-7).
 * @param board The 8x8 game board.
 * @param player The player ID making the move.
 * @param apply If true, modifies the board. If false, just checks validity.
 * @return True if any discs were flipped (valid move).
 */
bool processMove(int x, int y, int board[][8], int player, bool apply);

/**
 * @brief Wrapper for processMove with apply=false.
 * @param x Column index.
 * @param y Row index.
 * @param board The board array.
 * @param currentPlayer The player ID.
 * @return True if the move is valid according to Reversi rules.
 */
bool validateMove(int x, int y, int board[][8], int currentPlayer);