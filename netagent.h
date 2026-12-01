#pragma once

#include <atomic>

enum recieveData_ret {
    recieveData_SUCCESS = 0,
    recieveData_CONNECTION_CLOSED = -1
};

enum getConnectionStatus_ret {
    getConnectionStatus_GOOD = 0,
    getConnectionStatus_NO_HOST = -1,
    getConnectionStatus_ERR = -2,
};

namespace NARETURN {
    const int OK = 0;
    const int NO_NEW_DATA = -1;
    const int CONN_CLOSED_BY_PEER = -2;
    const int NO_CLIENT_ERR = -3;
    const int ERR = -4;
};

#ifndef __linux__
// Its Windows
#define WIN32_LEAN_AND_MEAN

#include <windows.h>
#include <ws2tcpip.h>
#include <winsock2.h>
#include <iostream>

#include "FastCont.h"
// #include <stdlib.h>

#define MAX_BUF_LEN 65536

#define DEFAULT_PORT "27014"
#define DEFAULT_PORT_UDP "27016"

class NetClient;

class NetClient {
    SOCKET ConnectSocket = INVALID_SOCKET;
    int err;

   public:
    char recvbuf[MAX_BUF_LEN];
    int init_recvbuflen = MAX_BUF_LEN;
    int recvbuflen = MAX_BUF_LEN;
    NetClient(std::string);
    NetClient();
    ~NetClient();
    int init(std::string);
    void closeConnection();

    int getConnectionStatus();

    int sendData(const char*, int);
    int recieveData();
};

// --------------------------------

struct ClientConnection;
class NetServer;

struct RecievedData {
    char data[MAX_BUF_LEN];
    int len = MAX_BUF_LEN;
};
struct ClientConnection {
    SOCKET socket = INVALID_SOCKET;
    RecievedData recieved;
};
class NetServer {
    SOCKET ListenSocket = INVALID_SOCKET;
    std::atomic<bool> accepting{false};
    FastCont<ClientConnection> ClientSockets;

   public:
    ~NetServer();
    void init();

    void stopAccepting();
    int acceptNewClient();  // return: -1 no_new_connection/error,  >= 0 ID of new accepted client
    int recieveData(int);
    int sendData(int, const char*, int);
    RecievedData* getLastData(int);

    void closeConnection(int);
};

// TODO unused, ne dela se, zgruntej kako client-server ID bo delu, nism se testiru nic src=https://www.binarytides.com/udp-socket-programming-in-winsock/
struct ClientData {
    RecievedData recieved;
    string ip;
    int port;
};
class NetServerUDP {
    FastCont<ClientData> clientData;
    SOCKET ListenSocket = INVALID_SOCKET;

   public:
    ~NetServerUDP();
    void init();
    int recieveData(bool*);
    int sendData(int, const char*, int);

    RecievedData* getLastData(int);
};

#include "netagent_c.cpp"
#include "netagent_s.cpp"
#include "netagent_s_udp.cpp"

#else
// Its Linux
#include <bits/stdc++.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <string>
#include <vector>
using namespace std;

class NetClientUDP {
    int port;
    string ip;
    int sockfd;
    struct sockaddr_in servaddr;
    socklen_t socketlen;

   public:
    NetClientUDP(int port, string ip);
    ~NetClientUDP();
    void send(const char* data, int len);
    int receive(char* buffer, int maxlen);
};

class NetServer {
    vector<int> clientSockets;
    int serverSocket = -1;
    sockaddr_in serverAddress;
    std::atomic<bool> accepting{false};
    void removeAndCloseClientSocket(int clientSocket);

   public:
    NetServer() = default;
    NetServer(int port);
    ~NetServer();
    int init(uint16_t listenPort, int maxConnections = 50); // Return 0 success, -1 fail

    void stopAccepting();
    int acceptNewClient();  // Blocking call, return: -1 error, >= 0 ID of new accepted client
    int receiveData(int clientSocket, char* buffer, int bufferSize); // Return from namespace NARETURN, or >= 0 for number of bytes received
    int sendData(int clientSocket, const char* data, int len); // Return 0 success, -1 fail

    void closeConnection(int);
    bool isConnected(int clientSocket);
};

class NetClient {
    int clientSocket = -1;

   public:
    NetClient(string address, int port);
    NetClient();
    ~NetClient();
    int init(string address, int port);
    void closeConnection();

    bool isConnected();

    int sendData(const char *data, int len); // Return >= 0 success, -1 fail
    int receiveData(char *data, int maxLen); // Return from namespace NARETURN
};

#include "netagent_c_udp_linux.cpp"
#include "netagent_s_linux.cpp"
#include "netagent_c_linux.cpp"
#endif