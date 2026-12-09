#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<arpa/inet.h>
#include<sys/socket.h>
#include<unistd.h>
#include<netinet/in.h>


int main(){

    int sockfd;
    int socket_new;
    char buffer[1024] = {0};

    struct sockaddr_in server;

    sockfd = socket(AF_INET, SOCK_STREAM,0);

    server.sin_family= AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(sockfd,(struct sockaddr *)&server, sizeof(server));

    listen(sockfd, 5);
    printf("server listening \n");

    socket_new = accept(sockfd,NULL,NULL);
    printf("Client connected");

    recv(socket_new, buffer, sizeof(buffer)-1, 0);
    printf("client: %s\n",buffer);

    char *message = "hello client";
    send(socket_new, message, strlen(message), 0);

    
    close(socket_new);
    close(sockfd);



    



    return 0;
}