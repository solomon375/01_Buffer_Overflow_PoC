#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cstring>

// 1. THE VULNERABLE FUNCTION
void handle_connection(int client_socket) {

    // Allocate exactly 64 bytes of memory on the stack for the buffer.
    char buffer[64];
    
    std::cout << "Connection received, waiting for data..." << std::endl;
    
    // THE FATAL FLAW:
    // recv() pulls data from the network into the buffer.
    // It is explicitly told to allow up to 500 bytes, ignoring the 64-byte limit.
    recv(client_socket, buffer, 500, 0);
        
    std::cout << "Data received successfully!" << std::endl;
        
    // Terminate the network connection for this specific client.
    close(client_socket);
}

// 2. THE MAIN FUNCTION (Network Setup)
int main() {

    // Request a TCP socket file descriptor from the Linux kernel.
    // AF_INET = IPv6.
    // SOCK_STREAM = TCP.
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    
    // Configure the network address settings.
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;           // Use standard IPv4
    server_address.sin_port = htons(9999);         // Listen on port 9999
    server_address.sin_addr.s_addr = INADDR_ANY;   // Bind to all local network interfaces
    
    // Attach the socket to the configured port and IP.
    bind(server_socket, (struct sockaddr*)&server_address, sizeof(server_address));
    
    // Put the socket into a passive listening state.
    listen(server_socket, 5);
    
    // Announce that the server is active.
    std::cout << "Server listening on port 9999..." << std::endl;

    // Keep the server running continuously to accept multiple connections.
    while (true) {
        
        // Pause and wait for an incoming connection. 
        // When connected, create a new socket specifically for that client.
        int client_socket = accept(server_socket, nullptr, nullptr);
        
        // Pass the new client connection to the vulnerable handler.
        handle_connection(client_socket);
    }
    
    return 0;
}
