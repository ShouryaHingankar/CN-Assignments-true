#include<stdio.h>
#include<stdlib.h>
#include<netinet/in.h>
#include<arpa/inet.h>
#include<sys/socket.h>
#include<string.h>
#include<unistd.h>

int main(){

    int sockfd;
    char buffer[1024] = {0};

    struct sockaddr_in server = {0};

    sockfd = socket(AF_INET,SOCK_STREAM,0);
    if (sockfd<0){
        perror("error");
        return 1;
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);

    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    connect(sockfd,(struct sockaddr*)&server, sizeof(server));

    send(sockfd, "hello", 5 ,0);
    printf("msg sent \n");

    recv(sockfd, buffer, sizeof(buffer)-1, 0);
    printf("%s\n", buffer);

    

    close(sockfd);


    return 0;
}