#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>

#define win_size 3

int main()
{

    int port=5566;
    char *ip="127.0.0.1";

    struct sockaddr_in server_addr,client_addr;
    int sockfd=socket(AF_INET,SOCK_DGRAM,0);

    server_addr.sin_addr.s_addr=inet_addr(ip);
    server_addr.sin_port=htons(port);
    server_addr.sin_family=AF_INET;

    if(bind(sockfd,(struct sockaddr*)&server_addr,sizeof(server_addr))==-1)
    {
        printf("Bind error\n");
        exit(1);
    }
    printf("Listening...\n");

    int recv[10]={0};
    socklen_t addr_size=sizeof(client_addr);

    int count=0;
    char buffer[1024];

    while(count<10)
    {
        int n=recvfrom(sockfd,buffer,sizeof(buffer),0,(struct sockaddr*)&client_addr,&addr_size);
        buffer[n]='\0';
        int x=atoi(buffer);

        printf("Server : Received packet %d\n",x);

        if(rand()%4==0)
        {
            printf("Server : NACK received for packet %d\n",x);
            sprintf(buffer,"%d",x);
        }
        else
        {
            if(!recv[x])
            {
                recv[x]=1;
                count++;
            }
            printf("Server : ACK for packet %d\n",x);
            sprintf(buffer,"ACK %d",x);
        }

        sendto(sockfd,buffer,strlen(buffer),0,(struct sockaddr*)&client_addr,addr_size);
    }

    close(sockfd);

    


}

