#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <time.h>
#include <string.h>

int main()
{
    srand(time(NULL));
    int port=5566;
    char *ip="127.0.0.1";

    struct sockaddr_in server_addr,client_addr;
    int sockfd=socket(AF_INET,SOCK_DGRAM,0);

    server_addr.sin_family=AF_INET;
    server_addr.sin_addr.s_addr=inet_addr(ip);
    server_addr.sin_port=htons(port);

    if(bind(sockfd,(struct sockaddr*)&server_addr,sizeof(server_addr))==-1)
    {
        printf("Connection error\n");
        exit(1);
    }
    printf("Listening..\n");
    int x=0;

    char buffer[1024];
    while(1)
    {
        socklen_t addr_size=sizeof(client_addr);
        int n=recvfrom(sockfd,buffer,sizeof(buffer),0,(struct sockaddr*)&client_addr,&addr_size);
        buffer[n]='\0';
        if(atoi(buffer)!=x)
        {
            printf("Server  : Received packet %s\n",buffer);
        }
        else
        {
            printf("Server  : Recieved (duplicate) packet %s\n",buffer);
        }
        x=atoi(buffer);
        sleep(1);
        if(rand()%2==0)
        {
            printf("Server : Sending ack from packet %s\n",buffer);
            sendto(sockfd,buffer,strlen(buffer),0,(struct sockaddr *)&client_addr,sizeof(client_addr));
        }
        
    

    }
    close(sockfd);
    

    


}