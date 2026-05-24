#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<arpa/inet.h>
#include<ctype.h>

#define PORT 8080

int main()
{
    int sockfd;
    char buffer[1024];

    struct sockaddr_in server_addr, client_addr;

    socklen_t len;

    // Create UDP socket
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    // Configure server
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind socket
    bind(sockfd,
        (struct sockaddr*)&server_addr,
        sizeof(server_addr));

    printf("UDP Server Waiting...\n");

    len = sizeof(client_addr);

    // Receive message
    recvfrom(sockfd,
            buffer,
            sizeof(buffer),
            0,
            (struct sockaddr*)&client_addr,
            &len);

    printf("Received: %s\n", buffer);

    // Convert to uppercase
    for(int i = 0; buffer[i] != '\0'; i++)
    {
        buffer[i] = toupper(buffer[i]);
    }

    // Send back to client
    sendto(sockfd,
          buffer,
          strlen(buffer),
          0,
          (struct sockaddr*)&client_addr,
          len);

    close(sockfd);

    return 0;
}
