#pragma once
#include <vector>
#include <mutex>
#include "../include/lobby.h"

// --- Configuration Constants ---
#define PORT 10001
#define LOBBY_COUNT 5
#define PREFIX_GAME "REV" // Protocol header to identify valid packets

// --- Status Codes ---
#define PAUSE_STATUS 3
#define ENDED_STATUS 0

// --- Global Shared Resources ---

/**
 * @brief List of all game lobbies.
 * Access should be thread-safe using lobbies_mutex.
 */
extern std::vector<Lobby> lobbies;

/**
 * @brief List of all currently connected client sockets.
 * Used for broadcasting or server-wide cleanup.
 */
extern std::vector<int> clientSockets;

/** Mutex for protecting the clientSockets vector. */
extern std::mutex clients_mutex;

/** Mutex for protecting the lobbies vector and game states. */
extern std::mutex lobbies_mutex;