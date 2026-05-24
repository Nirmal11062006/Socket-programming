#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<arpa/inet.h>

#define PORT 8080

int main()
{
    int sockfd;

    char message[] = "Networking Lab";
    char buffer[1024];

    struct sockaddr_in server_addr;

    socklen_t len;

    // Create UDP socket
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    // Configure server
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);

    inet_pton(AF_INET,
             "127.0.0.1",
             &server_addr.sin_addr);

    len = sizeof(server_addr);

    // Send message
    sendto(sockfd,
          message,
          strlen(message),
          0,
          (struct sockaddr*)&server_addr,
          len);

    printf("Sent: %s\n", message);

    // Receive response
    recvfrom(sockfd,
            buffer,
            sizeof(buffer),
            0,
            NULL,
            NULL);

    printf("Received: %s\n", buffer);

    close(sockfd);

    return 0;
}
