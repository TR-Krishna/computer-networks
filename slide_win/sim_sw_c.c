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

    char buffer[1024],res[1024];
    int pkcount=1;
    socklen_t addr_size=sizeof(server_addr);

    while(pkcount<=5)
    {
        sprintf(buffer,"%d",pkcount);
        printf("Client : Sending packet %s\n",buffer);
        sendto(sockfd,buffer,sizeof(buffer),0,(struct sockaddr*)&server_addr,addr_size);
        sleep(1);
        int n=recvfrom(sockfd,res,sizeof(res),0,(struct sockaddr*)&server_addr,&addr_size);
        buffer[n]='\0';
        printf("Client : Recieved ack for packet %s\n",res);
        pkcount++;

    }
    close(sockfd);
    


}