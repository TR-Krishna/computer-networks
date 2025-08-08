#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int port=5566;
    char *ip="127.0.0.1";

    struct sockaddr_in server_addr,client_addr;
    int sockfd=socket(AF_INET,SOCK_STREAM,0);

    server_addr.sin_addr.s_addr=inet_addr(ip);
    server_addr.sin_family=AF_INET;
    server_addr.sin_port=htons(port);

    if(connect(sockfd,(struct sockaddr*)&server_addr,sizeof(server_addr))==-1)
    {
        printf("Connection not established\n");
    }

    int buffer;
    printf("Enter number :");
    scanf("%d",&buffer);
    printf("number is :%d",buffer);

    send(sockfd,&buffer,sizeof(buffer),0);

    close(sockfd);

}













