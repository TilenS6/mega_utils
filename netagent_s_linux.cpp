#include "netagent.h"

// Implementation: https://www.geeksforgeeks.org/cpp/socket-programming-in-cpp/

NetServer::~NetServer() {
    stopAccepting();
    for (int clientSocket : clientSockets) {
        close(clientSocket);
    }
    if (serverSocket >= 0) close(serverSocket);
}
NetServer::NetServer(int port) {
    init(port);
}
int NetServer::init(uint16_t listenPort, int maxConnections) {
    serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (serverSocket == -1) {
        cerr << "Failed to create socket" << endl;
        return -1;
    }

    memset(&serverAddress, 0, sizeof(serverAddress));
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(listenPort);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    if (bind(serverSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) < 0) {
        cerr << "Failed to bind socket" << endl;
        return -1;
    }

    if (listen(serverSocket, maxConnections) < 0) {
        cerr << "Failed to listen on socket" << endl;
        return -1;
    }
    accepting.store(true);
    return 0;
}

void NetServer::stopAccepting() {
    if (accepting.exchange(false) && serverSocket >= 0)
        shutdown(serverSocket, SHUT_RDWR);
}

int NetServer::acceptNewClient() {
    if (!accepting.load()) return -1;
    int clientSocket = accept(serverSocket, nullptr, nullptr);
    if (clientSocket == -1) {
        if (accepting.load()) cerr << "Failed to accept new client" << endl;
        return -1;
    }
    if (!accepting.load()) {
        close(clientSocket);
        return -1;
    }
    clientSockets.push_back(clientSocket);
    return clientSocket;
}
int NetServer::receiveData(int clientSocket, char* buffer, int bufferSize) {
    memset(buffer, 0, bufferSize);
    int bytesReceived = recv(clientSocket, buffer, bufferSize, 0);
    if (bytesReceived == -1) {
        cerr << "Failed to receive data from client" << endl;
        return NARETURN::ERR;
    } else if (bytesReceived == 0) {
        removeAndCloseClientSocket(clientSocket);   
        cerr << "Connection closed by client" << endl;
        return NARETURN::CONN_CLOSED_BY_PEER;
    }
    return bytesReceived;
}
int NetServer::sendData(int clientSocket, const char* data, int len) {
    int bytesSent = send(clientSocket, data, len, 0);
    if (bytesSent == -1) {
        removeAndCloseClientSocket(clientSocket);     
        cerr << "Failed to send data to client" << endl;
        return NARETURN::CONN_CLOSED_BY_PEER;
    }
    return bytesSent;
}

void NetServer::closeConnection(int clientSocket) {
    removeAndCloseClientSocket(clientSocket);
}

void NetServer::removeAndCloseClientSocket(int clientSocket) {
    auto it = std::find(clientSockets.begin(), clientSockets.end(), clientSocket);
    if (it != clientSockets.end()) {
        close(clientSocket);
        clientSockets.erase(it);
    }
}

bool NetServer::isConnected(int clientSocket) {
    return std::find(clientSockets.begin(), clientSockets.end(), clientSocket) != clientSockets.end();
}