#include <iostream>
#include <string>
#include <WS2tcpip.h>
#include "tcp_message.h"
#pragma comment(lib, "ws2_32.lib")

using namespace std;

int main()
{
    string ipAddress = "127.0.0.1";
    int port = 54000;

    WSADATA data;
    WORD ver = MAKEWORD(2, 2);
    int wsResult = WSAStartup(ver, &data);
    if (wsResult != 0)
    {
        cerr << "Can't start Winsock, Err #" << wsResult << endl;
        return 1;
    }

    SOCKET sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == INVALID_SOCKET)
    {
        cerr << "Can't create socket, Err #" << WSAGetLastError() << endl;
        WSACleanup();
        return 1;
    }

    sockaddr_in hint{};
    hint.sin_family = AF_INET;
    hint.sin_port = htons(port);
    inet_pton(AF_INET, ipAddress.c_str(), &hint.sin_addr);
    int connResult = connect(sock, (sockaddr*)&hint, sizeof(hint));
    if (connResult == SOCKET_ERROR)
    {
        cerr << "Can't connect to server, Err #" << WSAGetLastError() << endl;
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    cout << "Connected to " << ipAddress << ':' << port << ". Enter /quit to exit." << endl;
    string userInput;
    string pending;
    string reply;
    while (true)
    {
        cout << "> ";
        if (!getline(cin, userInput) || userInput.empty())
        {
            break;
        }
        if (userInput.size() >= tcp_buffer_size)
        {
            cout << "Message must be shorter than 4096 bytes." << endl;
            continue;
        }
        if (!send_message(sock, userInput) || !receive_message(sock, pending, reply))
        {
            cerr << "Message exchange stopped." << endl;
            break;
        }

        cout << "SERVER> " << reply << endl;
        if (userInput == "/quit")
        {
            break;
        }
    }
    cout << "Connection closed." << endl;

    closesocket(sock);
    WSACleanup();
}
