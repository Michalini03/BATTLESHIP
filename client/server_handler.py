import socket
import time

SERVER_ADRESS = "127.0.0.1"
PORT = 10001
HEARTBEAT_INTERVAL = 2.0  # Send heartbeat every 2 seconds
TIMEOUT_LIMIT = 15.0       # Disconnect if no response for 15 seconds


class GameSocket:
    """
    A wrapper around the standard socket to allow adding custom attributes
    like 'last_response' for the heartbeat logic.
    """
    def __init__(self, real_socket):
        self.sock = real_socket
        self.last_response = time.time()

    def recv(self, bufsize):
        return self.sock.recv(bufsize)

    def sendall(self, data):
        return self.sock.sendall(data)

    def close(self):
        return self.sock.close()


def connect_to_server(server_address=SERVER_ADRESS, port=PORT):
    try:
        sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        sock.connect((server_address, port))

        return GameSocket(sock)

    except socket.error as e:
        print(f"Connection error: {e}")
        return None


def start_receive_thread(client_socket, server_queue):
    buffer = ""
    bad_message_count = 0
    MAX_BAD_MESSAGES = 5
    
    # 1. Set a timeout so recv() wakes up every 1.0 second
    client_socket.sock.settimeout(1.0) 
    
    try:
        while True:
            # --- GLOBAL TIMEOUT CHECK ---
            time_since_response = time.time() - client_socket.last_response
            if time_since_response > TIMEOUT_LIMIT:
                print(f"[Timeout] No data for {time_since_response:.1f}s. Disconnecting.")
                break # Break loop manually

            try:
                # 2. Try to read data
                data = client_socket.recv(1024)
            
            except socket.timeout:
                continue 
            
            except OSError:
                break

            if not data:
                print("[Server Thread] Server closed connection.")
                break

            client_socket.last_response = time.time()
            buffer += data.decode('utf-8')

            while "\n" in buffer:
                message, buffer = buffer.split("\n", 1)
                message = message.strip()
                
                if message:
                    if not message.startswith("REV"):
                        bad_message_count += 1
                        if bad_message_count >= MAX_BAD_MESSAGES:
                            raise ConnectionAbortedError("Too many invalid messages.")
                    else:
                        # Reset counter on valid message
                        bad_message_count = 0 

                        if "HEARTPOP" in message:
                            continue

                        server_queue.put(message)

    except (ConnectionResetError, ConnectionAbortedError):
        print("[Server Thread] Connection dropped.")
    except Exception as e:
        print(f"[Server Thread] Error: {e}")
    
    finally:
        print("[Server Thread] Cleanup started.")
        if client_socket:
            try:
                client_socket.close()
            except:
                pass
        
        server_queue.put("REV SERVER_DISCONNECT")


def start_heartbeat_thread(client_socket, server_queue):
    """
    Sends periodic heartbeat messages to the server to keep the connection alive.
    """
    try:
        while True:
            time.sleep(HEARTBEAT_INTERVAL)
            if client_socket.sock.fileno() == -1: break
            
            message = "REV HEARTBEAT\n"
            client_socket.sendall(message.encode('utf-8'))
    except:
        pass