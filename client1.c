#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<arpa/inet.h>

int main()
{
    int sock;
    struct sockaddr_in server_addr;
    char buffer[1024] = {0};

    // 1. Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);

    // 2. Configure server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);

    inet_pton(AF_INET, "127.0.0.1",
              &server_addr.sin_addr);

    // 3. Connect to server
    connect(sock,
           (struct sockaddr*)&server_addr,
           sizeof(server_addr));

    // 4. Send message
    send(sock, "Hello Server", 12, 0);

    // 5. Receive reply
    recv(sock, buffer, sizeof(buffer), 0);

    printf("Server Reply: %s\n", buffer);

    // 6. Close socket
    close(sock);

    return 0;
}
