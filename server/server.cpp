// Simple TCP server in C++
// Compile with: g++ server.cpp -o server
// Run with: ./server


#include <iostream>
#include <format>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <thread>

#define PORT 8080
#define BUFFER_SIZE 1024

void handleClientThread(int client_socket, sockaddr_in address) {
    while(true) { 
        
        char buffer[BUFFER_SIZE];

        int bytes = recv(client_socket , buffer,  BUFFER_SIZE, 0); // Message received by client
        
        std::string data(buffer, bytes); // Message casted to std::string type

        size_t pos = data.find('|');   // find delimiter position

        std::string pidStr = "[" + data.substr(0, pos) + "]: ";       // PID
        std::string message = data.substr(pos + 1);     // Message

        // If client returns nothing, Client has disconnected
        if (bytes <= 0) {
            std::cout << "Client" << pidStr <<" disconnected\n";
            break;
        }

        std::cout << "Client" << pidStr << message <<std::endl;

        std::string reply = std::format("Client IP:[{}] , Client PID:{} , Client Sent:{}\n", inet_ntoa(address.sin_addr), pidStr, message);
        std::cout << "Server responded to Client" << pidStr << "\n";

        send(client_socket, reply.c_str(), reply.size(), 0);

    }
}

void handleClient(int client_socket , sockaddr_in address) {
    while (true) {

        char buffer[BUFFER_SIZE];

        memset(buffer, 0, BUFFER_SIZE);

        int bytes = recv(client_socket, buffer, BUFFER_SIZE, 0);

        std::string data(buffer, bytes);

        size_t pos = data.find('|');   // find delimiter position

        std::string pidStr = "[" + data.substr(0, pos) + "]: ";       // PID
        std::string message = data.substr(pos + 1);     // Message

        if (bytes <= 0) {
            std::cout << "Client" << pidStr <<" disconnected\n";
            break;
        }

        std::cout << "Client" << pidStr << message <<std::endl;

        std::string reply = std::format("Client IP:[{}] , Client PID:{} , Client Sent:{}\n", inet_ntoa(address.sin_addr), pidStr, message);
        std::cout << "Server responded to Client" << pidStr << "\n";

        send(client_socket, reply.c_str(), reply.size(), 0);
    }
    close(client_socket);
}

int main() {

    int server_fd, client_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    int mode = 1; // 0 = single threaded , 1 = multi threaded

    // Create socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (server_fd < 0) {
        std::cerr << "Socket creation failed\n";
        return -1;
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind socket
    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        std::cerr << "Bind failed\n";
        return -1;
    }

    // Listen
    listen(server_fd, 5);

    std::cout << "Server listening on port " << PORT << std::endl;

    // Accept client
    while(true){
        int client_socket = accept(server_fd, (struct sockaddr*)&address, (socklen_t*)&addrlen);

        if (client_socket < 0) {
            std::cerr << "Accept failed\n";
            return -1;
        }

        std::cout << "Client connected | IP: " << inet_ntoa(address.sin_addr) <<"\n";

        if (mode == 0){
            handleClient(client_socket , address);
            close(client_socket);

        }else if (mode == 1) {
            std::thread t(handleClientThread , client_socket , address);
            t.detach();
        }
    }
    
    close(server_fd);

    return 0;
}

