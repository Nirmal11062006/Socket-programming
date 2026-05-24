#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<arpa/inet.h>
#include<sys/types.h>
#include<sys/socket.h>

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

    printf("Server Waiting...\n");

    while(1)
    {
        addr_len = sizeof(client_addr);

        // Accept client
        client_fd = accept(server_fd,
                          (struct sockaddr*)&client_addr,
                          &addr_len);

        if(client_fd < 0)
        {
            perror("Accept Failed");
            continue;
        }

        // Create child process
        int pid = fork();

        if(pid == 0)
        {
            // Child process

            memset(buffer, 0, sizeof(buffer));

            recv(client_fd,
                buffer,
                sizeof(buffer),
                0);

            printf("Client: %s\n", buffer);

            close(client_fd);

            exit(0);
        }
        else
        {
            // Parent process
            close(client_fd);
        }
    }

    close(server_fd);

    return 0;
}
