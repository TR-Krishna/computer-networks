#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int port=5566;
    char *ip="127.0.0.1";

    struct sockaddr_in server_addr,client_addr;
    socklen_t addr_size=sizeof(client_addr);
    int sockfd=socket(AF_INET,SOCK_STREAM,0);

    server_addr.sin_addr.s_addr=inet_addr(ip);
    server_addr.sin_port=htons(port);
    server_addr.sin_family=AF_INET;

    if(bind(sockfd,(struct sockaddr*)&server_addr,sizeof(server_addr))==-1)
    {
        printf("Bind error\n");    
        exit(1);
    }

    if(listen(sockfd,2)==-1)
    {
        printf("Not Listening...\n");
    }

    int n=accept(sockfd,(struct sockaddr*)&client_addr,&addr_size);
    if(n==-1)
    {
        printf("Accapting failed\n");
        exit(1);
    }

    int buffer;
    recv(n,&buffer,sizeof(buffer),0);
    printf("Data received :%d\n",buffer);

    int fact=1;

    for(int i=2;i<=buffer;i++)
    {
        fact*=i;
    }

    printf("Factorial of data : %d\n",fact);
    close(sockfd);

}