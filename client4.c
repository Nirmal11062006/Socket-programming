#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main()
{
    int sock;

    struct sockaddr_in server_addr;

    char buffer[BUFFER_SIZE];

    FILE *fp;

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

    // Open input file
    fp = fopen("input.txt", "r");

    int bytesRead;

    // Read and send file
    while((bytesRead =
          fread(buffer,
                sizeof(char),
                BUFFER_SIZE,
                fp)) > 0)
    {
        send(sock,
            buffer,
            bytesRead,
            0);
    }

    printf("File Sent Successfully\n");

    fclose(fp);

    close(sock);

    return 0;
}
