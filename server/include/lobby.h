#pragma once
#include "../include/player.h"
#include <string>

/**
 * @brief Manages the state of a single game session (Lobby).
 * * Handles player slots, game status (Waiting/Playing/Paused), 
 * board state, and the core rules for validating moves and 
 * calculating winners.
 */
class Lobby {
public:
      /**
       * @brief Constructs a new Lobby with a specific ID.
       * @param id The unique identifier for this lobby (0-4).
       */
      Lobby(int id);
      ~Lobby() = default;

      Player* player1;
      Player* player2;

      bool p1WantsRematch;
      bool p2WantsRematch;

      /** @return The lobby's unique ID. */
      int getId() const;

      /** * @brief Gets the current lobby status.
       * @return 1=Waiting, 2=Playing, 3=Paused, 0=Ended.
       */
      int getStatus() const;

      /** * @brief Updates the lobby status (e.g., to PAUSE_STATUS on disconnect).
       * @param newStatus The new status code.
       */
      void setStatus(int newStatus);

      /**
       * @brief Attempts to add a player to the lobby.
       * * Checks if P1 or P2 slots are empty.
       * @param player Pointer to the Player object to add.
       * @return 1 if assigned to Player 1, 2 for Player 2, 3 if full.
       */
      int setPlayer(Player* player);

      Player* getPlayer1();
      Player* getPlayer2();

      /** @return The socket descriptor of Player 1 (or -1 if not set). */
      int getPlayerSocket1();
      /** @return The socket descriptor of Player 2 (or -1 if not set). */
      int getPlayerSocket2();
      
      std::string getPlayer1Username();
      std::string getPlayer2Username();

      /**
       * @brief Checks if a specific socket belongs to this lobby.
       * @param clientSocket The socket to check.
       * @return True if the socket matches Player 1 or Player 2.
       */
      bool isUserConnected(int clientSocket);

      /**
       * @brief Handles a user reconnecting to a "Zombie" player slot.
       * * Matches the new player's username with the stored disconnected player
       * and updates the socket reference.
       * @param new_player The new Player object containing the fresh socket.
       * @return 1 or 2 (the player number restored), or -1 if no match.
       */
      int reconnectUser(Player new_player);

      /**
       * @brief Handles a player disconnecting.
       * * If the game is active, pauses it. If waiting, frees the slot.
       * @param socket The socket of the player to remove.
       */
      void removePlayer(int socket);

      /**
       * @brief Resets the lobby to its initial empty state.
       * * Clears board, players, and status.
       */
      void resetLobby();

      /**
       * @brief Checks if it is the specific client's turn.
       * @param clientSocket The socket requesting to move.
       * @return 1 if allowed, 0 if not their turn.
       */
      int canUserPlay(int clientSocket);

      /**
       * @brief Determines the winner based on disc count.
       * @return 1 (P1 wins), 2 (P2 wins), or 3 (Draw).
       */
      int calculateWinner();

      /**
       * @brief Validates and executes a move on the internal board.
       * * Calls gameLogic functions to flip discs if the move is valid.
       * @param x Column (0-7).
       * @param y Row (0-7).
       * @param clientSocket The player attempting the move.
       * @return True if the move was valid and applied.
       */
      bool validateAndApplyMove(int x, int y, int clientSocket);

      /**
       * @brief Serializes the board into a string for network transmission.
       * @return A 64-character string ('0'=Empty, '1'=P1, '2'=P2).
       */
      std::string getBoardStateString();

      /**
       * @brief Flags a player as wanting a rematch.
       * * If both players accept, triggers restartGame().
       * @param playerNum The player number (1 or 2).
       */
      void setRematch(int playerNum);

      /**
       * @brief Resets the board and scores but keeps players connected.
       */
      void restartGame();

private:
      int statusBeforePause;
      int lobbyId;
      int status;
      int board[8][8];
};