#include <iostream>
#include <string>
#include <WS2tcpip.h>
#pragma comment(lib, "ws2_32.lib")

using namespace std;

int main()
{
    WSADATA data;
    WORD version = MAKEWORD(2, 2);
    int wsOk = WSAStartup(version, &data);
    if (wsOk != 0)
    {
        cout << "Can't start Winsock! " << wsOk << endl;
        return 1;
    }

    SOCKET in = socket(AF_INET, SOCK_DGRAM, 0);
    if (in == INVALID_SOCKET)
    {
        cout << "Can't create socket! " << WSAGetLastError() << endl;
        WSACleanup();
        return 1;
    }

    sockaddr_in serverHint{};
    serverHint.sin_addr.S_un.S_addr = ADDR_ANY;
    serverHint.sin_family = AF_INET;
    serverHint.sin_port = htons(54000);

    if (bind(in, (sockaddr*)&serverHint, sizeof(serverHint)) == SOCKET_ERROR)
    {
        cout << "Can't bind socket! " << WSAGetLastError() << endl;
        closesocket(in);
        WSACleanup();
        return 1;
    }

    cout << "UDP server listening on port 54000" << endl;

    sockaddr_in client;
    int clientLength = sizeof(client);
    char buf[1024];

    while (true)
    {
        ZeroMemory(&client, sizeof(client));
        ZeroMemory(buf, sizeof(buf));
        clientLength = sizeof(client);

        int bytesIn = recvfrom(in, buf, sizeof(buf), 0, (sockaddr*)&client, &clientLength);
        if (bytesIn == SOCKET_ERROR)
        {
            int error = WSAGetLastError();
            cout << "Error receiving from client " << error << endl;
            if (error == WSAEMSGSIZE)
            {
                continue;
            }
            break;
        }

        char clientIp[256]{};
        inet_ntop(AF_INET, &client.sin_addr, clientIp, sizeof(clientIp));
        if (bytesIn > 0 && buf[bytesIn - 1] == '\0')
        {
            --bytesIn;
        }
        cout << "Message recv from " << clientIp << " : " << string(buf, bytesIn) << endl;
    }

    closesocket(in);
    WSACleanup();
}
