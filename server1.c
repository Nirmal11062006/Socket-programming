#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<arpa/inet.h>

int main()
{
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024] = {0};
    socklen_t addr_len;

    // 1. Create socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    // 2. Configure server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // 3. Bind socket to IP and port
    bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr));

    // 4. Listen for connections
    listen(server_fd, 5);

    printf("Server waiting...\n");

    addr_len = sizeof(client_addr);

    // 5. Accept client connection
    client_fd = accept(server_fd,
                      (struct sockaddr*)&client_addr,
                      &addr_len);

    printf("Client Connected: %s\n",
           inet_ntoa(client_addr.sin_addr));

    // 6. Receive message
    recv(client_fd, buffer, sizeof(buffer), 0);

    printf("Received: %s\n", buffer);

    // 7. Send reply
    send(client_fd, "Hello Client", 12, 0);

    // 8. Close sockets
    close(client_fd);
    close(server_fd);

    return 0;
}
