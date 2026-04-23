#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <errno.h>
#include <string.h>
#include <signal.h>

#define PORT_NO 3490
#define BACKLOG 10

void handle_sigint(int sig){
    write(1, "\nServer shutting down...\n", 26);
    exit(0);
}

int main(){
    signal(SIGCHLD, SIG_IGN);
    signal(SIGINT, handle_sigint);
    printf("---------server---------\n");
    int socket_fd, new_fd;
    struct sockaddr_in my_addr = {0};
    struct sockaddr_in their_addr = {0};

    socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if(socket_fd < 0){
        perror("Socket Failed.");
        printf("Error Code: %d", errno);
        printf("Error message: %s", strerror(errno));
        exit(1);
    }
    printf("Socket is about to ready....\n");

    my_addr.sin_family = AF_INET;
    my_addr.sin_port = htons(PORT_NO);
    my_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    int yes = 1;
    setsockopt(socket_fd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));

    if(bind(socket_fd, (struct sockaddr*) &my_addr, sizeof(my_addr)) == -1){
        perror("Socket Connection failed.");
        printf("Error Code: %d", errno);
        printf("Error message: %s", strerror(errno));
        exit(1);
    }
    printf("Socket is Ready.\n Now start listening\n");

    if(listen(socket_fd, BACKLOG) == -1){
        perror("Listening failed.");
        printf("Error Code: %d", errno);
        printf("Error message: %s", strerror(errno));
        exit(1);
    }

    while(1){
        socklen_t their_size = sizeof(their_addr);
        new_fd = accept(socket_fd, (struct sockaddr*)&their_addr, &their_size);
        if(new_fd == -1){
            perror("accept failed.");
            printf("Error Code: %d", errno);
            printf("Error message: %s", strerror(errno));
            exit(1);
        }
        char ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &(their_addr.sin_addr), ip, INET_ADDRSTRLEN);
        printf("Server: Got Connection From %s\n", ip);

        if(fork() == 0){
            close(socket_fd);
            char buffer[1024];
            while(1){
                int bytes = recv(new_fd, buffer, sizeof(buffer) - 1, 0);
                if (bytes == 0) {
                    printf("Client disconnected\n");
                    break;
                }
                if(bytes < 0){
                    perror("Receive failed");
                    break;
                }
                buffer[bytes] = 0;
                printf("Client says: %s\n", buffer);
                buffer[strcspn(buffer, "\n")] = 0;
                if(strcmp(buffer, "exit") == 0)
                    break;
                printf("Echo msg: %s\n", buffer);

                if(send(new_fd, buffer, strlen(buffer), 0) == -1){
                    perror("send");
                    close(new_fd);
                    exit(1);
                }
            }
            close(new_fd);
            exit(0);
        }

        close(new_fd);
    }

    return 0;
}