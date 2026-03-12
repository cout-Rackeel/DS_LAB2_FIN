// Simple TCP client in C++
// Compile with: g++ client.cpp -o client
// Run with: ./client
// Make sure the server is running before starting the client

#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>


#define PORT 8080
#define BUFFER_SIZE 1024

int main() {

    int sock;
    struct sockaddr_in server_addr;

    char buffer[BUFFER_SIZE];

    sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock < 0) {
        std::cerr << "Socket creation error\n";
        return -1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);

    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        std::cerr << "Connection failed\n";
        return -1;
    }

    std::cout << "Connected to server\n";

    while (true) {

        std::string message;
        pid_t pid = getpid();


        std::cout << "Client: "  ;
        std::getline(std::cin, message);

        std::string payload = std::to_string(pid) + "|" + message;

        send(sock, payload.c_str(), payload.size() , 0);

        memset(buffer, 0, BUFFER_SIZE);

        int bytes = recv(sock, buffer, BUFFER_SIZE, 0);

        if (bytes <= 0) {
            std::cout << "Server disconnected\n";
            break;
        }

        std::cout << "Server: " << buffer << std::endl;
    }

    close(sock);

    return 0;
}