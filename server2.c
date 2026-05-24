#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<arpa/inet.h>

#define PORT 8080

int main()
{
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len;

    char buffer[1024];

    // Create socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    // Configure server
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind
    bind(server_fd,
        (struct sockaddr*)&server_addr,
        sizeof(server_addr));

    // Listen
    listen(server_fd, 5);

    printf("Waiting for client...\n");

    addr_len = sizeof(client_addr);

    // Accept connection
    client_fd = accept(server_fd,
                      (struct sockaddr*)&client_addr,
                      &addr_len);

    printf("Client Connected!\n");

    while(1)
    {
        memset(buffer, 0, sizeof(buffer));

        // Receive message
        recv(client_fd, buffer, sizeof(buffer), 0);

        printf("[Client]: %s", buffer);

        // Exit condition
        if(strncmp(buffer, "exit", 4) == 0)
        {
            printf("Chat Ended\n");
            break;
        }

        // Server reply
        printf("[Server]: ");
        fgets(buffer, sizeof(buffer), stdin);

        send(client_fd, buffer, strlen(buffer), 0);

        if(strncmp(buffer, "exit", 4) == 0)
        {
            printf("Chat Ended\n");
            break;
        }
    }

    close(client_fd);
    close(server_fd);

    return 0;
}
