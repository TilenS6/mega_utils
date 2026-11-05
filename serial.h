#pragma once
#include <iostream>
#include <cerrno>
#include <cstring>
#include <sys/ioctl.h>
#include <boost/asio.hpp>
using namespace std;
using namespace boost;

class Serial {
    asio::io_context io;
    asio::serial_port serial;

public:
    Serial(const string& portname, unsigned int baud_rate);
    ~Serial();

    bool open(const string& portname, unsigned int baud_rate);
    void close();

    int pendingBytes();

    char readByte(system::error_code &ec);
    char readByte(bool *errorOccurred);
    char readByte();
    size_t read(char *buffer, size_t length);
    string readUntilDelimiter(char delimiter = '\n'); // Does not include the delimiter in the returned string

    void write(const char *buffer, size_t length);

    bool isOpen();
};

#include "serial.cpp"