import arcade
import threading
import queue
from lobby_view import LobbyView


WINDOW_WIDTH = 1280
WINDOW_HEIGHT = 720
WINDOW_TITLE = "REVERSI"


def main():
    """ Main function """

    print("[Main Thread] Starting the game window...")
    try:
        window = arcade.Window(WINDOW_WIDTH, WINDOW_HEIGHT, WINDOW_TITLE)
        lobby_view = LobbyView()
        window.show_view(lobby_view)
        arcade.run()
    except Exception as e:
        print(f"[Main Thread] Error starting the game window: {e}")
    finally:
        print("[Main Thread] Game window closed.")


if __name__ == "__main__":
    main()
