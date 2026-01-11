#pragma once
#include <string>

/**
 * @brief Represents the server-side state of a client.
 * * Used in the State Machine to ensure commands are processed
 * in the correct order (e.g., cannot MOVE before JOIN).
 */
enum ClientState {
    STATE_LOGIN,     // Connected, but no username yet
    STATE_MENU,      // Logged in, browsing lobbies
    STATE_WAITING,   // Inside a lobby, alone
    STATE_PLAYING,   // Inside a lobby, game is active
    STATE_GAME_OVER  // Game finished
};

/**
 * @brief Holds connection data and identity for a connected user.
 */
class Player {
public:
    int socket;           ///< The active TCP file descriptor.
    std::string username; ///< The display name (set via REV CREATE).
    int tolerance;        ///< Counter for malformed commands (Security).
    
    ClientState state;    ///< Current position in the State Diagram.

    Player(int s) : socket(s), tolerance(0), state(STATE_MENU) {}

    void appendName(std::string name) { username = name; }
};