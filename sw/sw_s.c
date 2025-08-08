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
    int sockfd=socket(AF_INET,SOCK_DGRAM,0);

    server_addr.sin_family=AF_INET;
    server_addr.sin_addr.s_addr=inet_addr(ip);
    server_addr.sin_port=htons(port);

    socklen_t addr_size=sizeof(client_addr);

    if(bind(sockfd,(struct sockaddr*)&server_addr,sizeof(server_addr))==-1)
    {
        printf("Bind Error\n");
        exit(1);
    }

    char buffer[1024];
    int y=0;
    while(1)
    {
        int n=recvfrom(sockfd,buffer,sizeof(buffer),0,(struct sockaddr*)&client_addr,&addr_size);
        buffer[n]='\0';
        
        int x=atoi(buffer);

        if(x!=y)
        {
            printf("Server : Received packet %s\n",buffer);
        }

        else
        {
            printf("Server : Packet %s not recieved\n",buffer);
        }
        y=atoi(buffer);

        int t=(rand()%4);
        if(t!=0)
        {
            printf("Server : Sending ack for packet%d\n",y);
            sendto(sockfd,buffer,sizeof(buffer),0,(struct sockaddr*)&client_addr,addr_size);
        }
        else
        {
            printf("Sending Timeout\n");
            sendto(sockfd,buffer,sizeof(buffer),0,(struct sockaddr*)&client_addr,addr_size);
        }

    }

    close(sockfd);


}