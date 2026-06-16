#include <iostream>
#include <string>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>

using namespace std;

const int PORT = 54000;
const int BUFFER_SIZE = 4096;

// This function creates the server socket
int createServerSocket() {
    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (serverSocket == -1) {
        cerr << "Error creating server socket." << endl;
        return -1;
    }

    return serverSocket;
}

// This function binds the server socket to an IP address and port
bool bindServerSocket(int serverSocket, sockaddr_in& serverAddress) {
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(PORT);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    int bindResult = ::bind(serverSocket, (sockaddr*)&serverAddress, sizeof(serverAddress));

    if (bindResult == -1) {
        cerr << "Error binding server socket." << endl;
        return false;
    }

    return true;
}

// This function starts listening for client connections
bool startListening(int serverSocket) {
    int listenResult = listen(serverSocket, SOMAXCONN);

    if (listenResult == -1) {
        cerr << "Error listening for connections." << endl;
        return false;
    }

    return true;
}

// This function accepts one client connection
int acceptClientConnection(int serverSocket) {
    sockaddr_in clientAddress;
    socklen_t clientSize = sizeof(clientAddress);

    int clientSocket = accept(serverSocket, (sockaddr*)&clientAddress, &clientSize);

    if (clientSocket == -1) {
        cerr << "Error accepting client connection." << endl;
        return -1;
    }

    char clientIp[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &clientAddress.sin_addr, clientIp, INET_ADDRSTRLEN);

    cout << "Client connected from IP: " << clientIp << endl;

    return clientSocket;
}

// This function receives and displays messages from the client
void receiveMessages(int clientSocket) {
    char buffer[BUFFER_SIZE];

    while (true) {
        memset(buffer, 0, BUFFER_SIZE);

        int bytesReceived = recv(clientSocket, buffer, BUFFER_SIZE, 0);

        if (bytesReceived <= 0) {
            cout << "Client disconnected." << endl;
            break;
        }

        string message(buffer, bytesReceived);

        cout << "Client: " << message << endl;

        if (message == "exit") {
            cout << "Client ended the chat." << endl;
            break;
        }

        string response = "Server received: " + message;
        send(clientSocket, response.c_str(), response.size(), 0);
    }
}

// Main program for the server
int main() {
    sockaddr_in serverAddress;

    cout << "Starting server..." << endl;

    int serverSocket = createServerSocket();

    if (serverSocket == -1) {
        return 1;
    }

    if (!bindServerSocket(serverSocket, serverAddress)) {
        close(serverSocket);
        return 1;
    }

    if (!startListening(serverSocket)) {
        close(serverSocket);
        return 1;
    }

    cout << "Server is listening on port " << PORT << endl;
    cout << "Waiting for a client to connect..." << endl;

    int clientSocket = acceptClientConnection(serverSocket);

    if (clientSocket == -1) {
        close(serverSocket);
        return 1;
    }

    receiveMessages(clientSocket);

    close(clientSocket);
    close(serverSocket);

    cout << "Server closed." << endl;

    return 0;
}