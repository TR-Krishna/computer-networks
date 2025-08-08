#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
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

    if(bind(sockfd,(struct sockaddr*)&server_addr,sizeof(server_addr))==-1)
    {
        printf("Bind error\n");
        exit(1);
    }
    printf("Listening...\n");

    char buffer[1024];
    int pkcount=0;
    socklen_t addr_size=sizeof(client_addr);
  
    while(1)
    {
        int n=recvfrom(sockfd,buffer,sizeof(buffer),0,(struct sockaddr*)&client_addr,&addr_size);
        buffer[n]='\0';
        printf("Server : Received packet %s\n",buffer);

        sleep(1);
        printf("Server : Sending ack\n");
        sendto(sockfd,buffer,sizeof(buffer),0,(struct sockaddr*)&client_addr,addr_size);

    }
    close(sockfd);


}