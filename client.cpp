#include <iostream>
#include <string>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>

using namespace std;

const string SERVER_IP = "127.0.0.1";
const int PORT = 54000;
const int BUFFER_SIZE = 4096;

// This function creates the client socket
int createClientSocket() {
    int clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (clientSocket == -1) {
        cerr << "Error creating client socket." << endl;
        return -1;
    }

    return clientSocket;
}

// This function prepares the server address
bool setupServerAddress(sockaddr_in& serverAddress) {
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(PORT);

    int result = inet_pton(AF_INET, SERVER_IP.c_str(), &serverAddress.sin_addr);

    if (result <= 0) {
        cerr << "Invalid server IP address." << endl;
        return false;
    }

    return true;
}

// This function connects the client to the server
bool connectToServer(int clientSocket, sockaddr_in& serverAddress) {
    int connectResult = connect(clientSocket, (sockaddr*)&serverAddress, sizeof(serverAddress));

    if (connectResult == -1) {
        cerr << "Could not connect to server." << endl;
        return false;
    }

    return true;
}

// This function sends messages to the server and receives responses
void chatWithServer(int clientSocket) {
    string message;
    char buffer[BUFFER_SIZE];

    cout << "Connected to server." << endl;
    cout << "Type messages and press Enter." << endl;
    cout << "Type 'exit' to end the chat." << endl;

    while (true) {
        cout << "\nYou: ";
        getline(cin, message);

        if (message.empty()) {
            cout << "Message cannot be empty." << endl;
            continue;
        }

        send(clientSocket, message.c_str(), message.size(), 0);

        if (message == "exit") {
            cout << "Ending chat..." << endl;
            break;
        }

        memset(buffer, 0, BUFFER_SIZE);

        int bytesReceived = recv(clientSocket, buffer, BUFFER_SIZE, 0);

        if (bytesReceived <= 0) {
            cout << "Server disconnected." << endl;
            break;
        }

        string response(buffer, bytesReceived);
        cout << response << endl;
    }
}

// Main program for the client
int main() {
    sockaddr_in serverAddress;

    int clientSocket = createClientSocket();

    if (clientSocket == -1) {
        return 1;
    }

    if (!setupServerAddress(serverAddress)) {
        close(clientSocket);
        return 1;
    }

    if (!connectToServer(clientSocket, serverAddress)) {
        close(clientSocket);
        return 1;
    }

    chatWithServer(clientSocket);

    close(clientSocket);

    cout << "Client closed." << endl;

    return 0;
}