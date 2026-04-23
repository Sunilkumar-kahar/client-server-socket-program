#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/socket.h>
#include<errno.h>
#include<netinet/in.h>
#include<arpa/inet.h>
#include<string.h>

#define PORT_NO 3490

int main(){
    int socket_fd;
    struct sockaddr_in server_addr = {0};
    char buffer[1024] = {0};

    socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if(socket_fd < 0){
        perror("Socket Failed.");
        printf("Error Code: %d", errno);
        printf("Error message: %s", strerror(errno));
        exit(1);
    }
    printf("Socket is about to ready....\n");

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT_NO);

    if(inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr) <= 0){
        perror("Invalid address");
        exit(1);
    }

    if(connect(socket_fd, (struct sockaddr*) &server_addr, sizeof(server_addr)) < 0){
        perror("Connection failed");
        exit(1);
    }

    printf("Connected to server...\n");

    if(send(socket_fd, "Hello, Server!\n", 16, 0) == -1){
        perror("send");
        close(socket_fd);
        exit(1);
    }

    while(1){
        int bytes = recv(socket_fd, buffer, sizeof(buffer) - 1, 0);
        if (bytes == 0) {
            printf("Server closed connection\n");
            break;
        }
        if (bytes < 0) {
            perror("Receive failed");
            close(socket_fd);
            exit(1);
        }

        buffer[bytes] = '\0';
        printf("Server says: %s\n", buffer);
        printf("Enter Msg: ");
        fflush(stdout);
        fgets(buffer, sizeof(buffer), stdin);
        buffer[strcspn(buffer, "\n")] = 0;
        if(send(socket_fd, buffer, strlen(buffer), 0) == -1){
            perror("send");
            close(socket_fd);
            exit(1);
        }
        if(strcmp(buffer, "exit") == 0)
            break;
    }

    close(socket_fd);

    return 0;
}