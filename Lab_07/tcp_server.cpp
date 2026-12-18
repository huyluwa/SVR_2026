#include <iostream>
#include <WS2tcpip.h>
#include <string>
#include "tcp_message.h"
#pragma comment(lib, "ws2_32.lib")

using namespace std;

int main()
{
    WSADATA wsData;
    WORD ver = MAKEWORD(2, 2);
    int wsOk = WSAStartup(ver, &wsData);
    if (wsOk != 0)
    {
        cerr << "Can't initialize Winsock! " << wsOk << endl;
        return 1;
    }

    SOCKET listening = socket(AF_INET, SOCK_STREAM, 0);
    if (listening == INVALID_SOCKET)
    {
        cerr << "Can't create a socket! " << WSAGetLastError() << endl;
        WSACleanup();
        return 1;
    }

    sockaddr_in hint{};
    hint.sin_family = AF_INET;
    hint.sin_port = htons(54000);
    hint.sin_addr.S_un.S_addr = INADDR_ANY;
    if (bind(listening, (sockaddr*)&hint, sizeof(hint)) == SOCKET_ERROR ||
        listen(listening, SOMAXCONN) == SOCKET_ERROR)
    {
        cerr << "Can't listen on port 54000! " << WSAGetLastError() << endl;
        closesocket(listening);
        WSACleanup();
        return 1;
    }
    cout << "TCP server listening on port 54000" << endl;

    sockaddr_in client{};
    int clientSize = sizeof(client);
    SOCKET clientSocket = accept(listening, (sockaddr*)&client, &clientSize);
    if (clientSocket == INVALID_SOCKET)
    {
        cerr << "Can't accept connection! " << WSAGetLastError() << endl;
        closesocket(listening);
        WSACleanup();
        return 1;
    }

    char host[NI_MAXHOST]{};
    char service[NI_MAXSERV]{};
    if (getnameinfo((sockaddr*)&client, sizeof(client), host, sizeof(host), service,
                    sizeof(service), NI_NUMERICHOST | NI_NUMERICSERV) == 0)
    {
        cout << host << " connected on port " << service << endl;
    }
    else
    {
        inet_ntop(AF_INET, &client.sin_addr, host, sizeof(host));
        cout << host << " connected on port " << ntohs(client.sin_port) << endl;
    }
    closesocket(listening);

    string pending;
    string message;
    while (receive_message(clientSocket, pending, message))
    {
        cout << "CLIENT> " << message << endl;
        if (!send_message(clientSocket, message))
        {
            cerr << "Error sending to client! " << WSAGetLastError() << endl;
            break;
        }
        if (message == "/quit")
        {
            break;
        }
    }
    cout << "Connection closed." << endl;

    closesocket(clientSocket);
    WSACleanup();
}
