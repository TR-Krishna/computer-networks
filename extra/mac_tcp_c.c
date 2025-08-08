#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <string.h>

int main()
{
    int port=5566;
    char *ip="127.0.0.1";

    struct sockaddr_in server_addr,client_addr;
    socklen_t addr_size;

    int sockfd=socket(AF_INET,SOCK_STREAM,0);

    server_addr.sin_addr.s_addr=inet_addr(ip);
    server_addr.sin_family=AF_INET;
    server_addr.sin_port=htons(port);


    if(connect(sockfd,(struct sockaddr*)&server_addr,sizeof(server_addr))==-1)
    {
        printf("Connection Error\n");
        exit(1);
    }

    printf("Client : Requesting mac and ip address\n");
    char buffer[]="GET MAC IP";
    send(sockfd,buffer,strlen(buffer),0);
    memset(buffer, 0, sizeof(buffer));


    int bytes = recv(sockfd, buffer, sizeof(buffer) - 1, 0);
if (bytes > 0)
    buffer[bytes] = '\0';

    printf("Client : %s\n",buffer);

    close(sockfd);




}






