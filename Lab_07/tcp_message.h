#pragma once

#include <string>
#include <WS2tcpip.h>

constexpr int tcp_buffer_size = 4096;

inline bool send_message(SOCKET socket, const std::string& message)
{
    int size = static_cast<int>(message.size() + 1);
    int sent = 0;
    while (sent < size)
    {
        int bytesSent = send(socket, message.c_str() + sent, size - sent, 0);
        if (bytesSent <= 0)
        {
            return false;
        }
        sent += bytesSent;
    }
    return true;
}

inline bool receive_message(SOCKET socket, std::string& pending, std::string& message)
{
 
    auto end = pending.find('\0');
    while (end == std::string::npos && pending.size() < tcp_buffer_size)
    {
        char buf[tcp_buffer_size];
        int bytesReceived = recv(socket, buf, sizeof(buf), 0);
        if (bytesReceived <= 0)
        {
            return false;
        }

        auto previousSize = pending.size();
        pending.append(buf, bytesReceived);
        end = pending.find('\0', previousSize);
    }

    if (end == std::string::npos || end >= tcp_buffer_size)
    {
        return false;
    }

    message = pending.substr(0, end);
    pending.erase(0, end + 1);
    return true;
}
