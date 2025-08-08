#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <arpa/inet.h>
#include <unistd.h>

int main()
{
    int sockfd;
    char *ip="127.0.0.1";
    int port=5566;
    struct sockaddr_in client_addr,server_addr;
    socklen_t addr_size;

    char buffer[1024];
    sockfd=socket(AF_INET,SOCK_STREAM,0);
    if(sockfd<0)
    {
        printf("[-]Server Error\n");
        exit(1);
    }

    server_addr.sin_port=htons(port);
    server_addr.sin_family=AF_INET;
    server_addr.sin_addr.s_addr=inet_addr(ip);

    if(bind(sockfd,(struct sockaddr *)&server_addr,sizeof(server_addr))==-1)
    {
        printf("Bind error\n");
        exit(1);
    }

    if(listen(sockfd,5)==0)
    {
        printf("Listening\n");
    }

    addr_size=sizeof(client_addr);
    int newsock=accept(sockfd,(struct sockaddr *)&client_addr,&addr_size);
    if((newsock)==-1)
    {
        perror("Accept error\n");
    }

    recv(newsock,buffer,sizeof(buffer),0);
    printf("Data :  %s\n",buffer);
    close(sockfd);

    return 0;
}
