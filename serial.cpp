#define WIN32_LEAN_AND_MEAN
#include "serial.hpp"
#include <Windows.h>
#include <iostream>



Serial::Serial() : hPort(INVALID_HANDLE_VALUE), connected(false) {}

Serial::~Serial() {
    if (connected) {
        close();
    }
}

bool Serial::open(const std::string& portname, unsigned int baud_rate) {

    std::wstring winport_name = L"\\\\.\\" + std::wstring(portname.begin(), portname.end());
    

    hPort = CreateFileW(winport_name.c_str(), GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    
    if (hPort == INVALID_HANDLE_VALUE) {
        return false;
    }

    DCB dcb = {0};
    dcb.DCBlength = sizeof(dcb);
    
    if (!GetCommState(hPort, &dcb)) {
        CloseHandle(hPort); 
        return false;
    }
    
    dcb.BaudRate = baud_rate;
    dcb.ByteSize = 8;
    dcb.Parity = NOPARITY; 
    dcb.StopBits = ONESTOPBIT;

    if (!SetCommState(hPort, &dcb)) {
        CloseHandle(hPort);
        return false;
    }

    COMMTIMEOUTS timeouts = {0};
    timeouts.ReadIntervalTimeout = 50;
    timeouts.ReadTotalTimeoutConstant = 50;
    timeouts.ReadTotalTimeoutMultiplier = 10;
    timeouts.WriteTotalTimeoutConstant = 50;
    timeouts.WriteTotalTimeoutMultiplier = 10;

    if (!SetCommTimeouts(hPort, &timeouts)) {
        CloseHandle(hPort);
        return false;
    }

    connected = true;
    return true;
}

void Serial::close() {
    if (connected) {
        CloseHandle(hPort);
        hPort = INVALID_HANDLE_VALUE;
        connected = false;
    }
}

bool Serial::isOpen(){ 
    
    return connected;
}

int Serial::read(uint8_t* buffer, unsigned int bytesToRead) {
    if (!connected) return -1;
    DWORD bytesRead = 0;

    if (!ReadFile(hPort, buffer, bytesToRead, &bytesRead, NULL)) {
        return -1;
    }
    return bytesRead;
}

int Serial::write(const uint8_t* data, unsigned int length) {
    if (!connected) return -1;
    DWORD bytesWritten = 0;
    if (!WriteFile(hPort, data, length, &bytesWritten, NULL)) {
        return -1;
    }
    return bytesWritten;
}

int Serial::write(const std::string& text) {
    return write(reinterpret_cast<const uint8_t*>(text.c_str()), text.length());
}

int Serial::write(const std::vector<uint8_t>& data) {
    return write(data.data(), data.size());
}