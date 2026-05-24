#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<arpa/inet.h>

#define PORT 8080

int main()
{
    int sock;

    struct sockaddr_in server_addr;

    char buffer[1024];

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);

    // Configure server
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);

    inet_pton(AF_INET,
             "127.0.0.1",
             &server_addr.sin_addr);

    // Connect to server
    connect(sock,
           (struct sockaddr*)&server_addr,
           sizeof(server_addr));

    printf("Enter Name and Roll Number:\n");

    fgets(buffer, sizeof(buffer), stdin);

    // Send data
    send(sock,
        buffer,
        strlen(buffer),
        0);

    printf("Data Sent\n");

    close(sock);

    return 0;
}
