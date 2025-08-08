#include <stdio.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>


int main()
{
    char *ip="127.0.0.1";
    int port=5566;
    char buffer[1024];
    struct sockaddr_in server_addr;
    int sockfd;
    sockfd=socket(AF_INET,SOCK_STREAM,0);

    server_addr.sin_family=AF_INET;
    server_addr.sin_port=htons(port);
    server_addr.sin_addr.s_addr=inet_addr(ip);

    if(connect(sockfd,(struct sockaddr *)&server_addr,sizeof(server_addr))==-1)
    {
        printf("error\n");
    }

    printf("Send message : \n");
    fgets(buffer,sizeof(buffer),stdin);
    send(sockfd,buffer,strlen(buffer),0);
    close(sockfd);

}