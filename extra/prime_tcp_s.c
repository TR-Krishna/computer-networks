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

    int buffer;
    socklen_t addr_size=sizeof(client_addr);

    if(bind(sockfd,(struct sockaddr*)&server_addr,sizeof(server_addr))==-1)
    {
        printf("Bind error\n");
    }

    if(listen(sockfd,2)==-1)
    {
        printf("Not Listening...\n");
    }

    printf("Listening...\n");

    int n;
    if((n=accept(sockfd,(struct sockaddr*)&client_addr,&addr_size))==-1)
    {
        printf("Not acceptable\n");
    }

    recv(n,&buffer,sizeof(buffer),0);
    
    printf("Received data: %d\n",buffer);

    int flag=0;
    for(int i=2;i<buffer;i++)
    {
        if(buffer%i==0)
        {
            printf("Not a prime number\n");
            flag=0;
            break;
            
        }
        else
        {
            flag=1;
        }
    }

    if(flag==1)
    {
        printf("Prime number\n");
    }

    close(sockfd);
    

}
