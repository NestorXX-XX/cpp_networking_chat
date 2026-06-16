# Overview

As a software engineer, I am working to improve my understanding of networking and how two C++ programs can communicate with each other.

This software is a simple client-server chat program written in C++. The project has two programs: a server and a client. The server waits for a connection, and the client connects to the server using localhost. After they are connected, the client can send messages to the server, and the server sends a response back.

My purpose for creating this software is to practice basic networking concepts, including sockets, IP addresses, ports, client-server communication, sending data, and receiving data.

[Software Demo Video](https://youtu.be/S2cJ3H6J9os)

# Network Communication

For this project, I created a basic client-server application.

The server listens on port `54000`, and the client connects to the server using the IP address `127.0.0.1`, which means localhost. This allows both programs to run on the same computer while still demonstrating network communication.

The program uses sockets to send and receive messages:

* The server creates a socket and waits for a client connection.
* The client creates a socket and connects to the server.
* The client sends messages to the server.
* The server receives the messages and prints them.
* The server sends a response back to the client.
* The client receives and displays the server response.

# Development Environment

I used Visual Studio Code to write and edit the program. I also used the VS Code integrated terminal to compile and run the software.

The programming language I used was C++. The program uses the `<iostream>`, `<string>`, `<cstring>`, `<unistd.h>`, and `<arpa/inet.h>` libraries. I used `iostream` for input and output, `string` for messages, `cstring` to clear the message buffer, `unistd.h` to close sockets, and `arpa/inet.h` for socket networking functions.

# How to Run the Program

Compile the server and client:

```bash
g++ server.cpp -o server -std=c++17
g++ client.cpp -o client -std=c++17