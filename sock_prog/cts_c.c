//CLIENT-SIDE
//Client sends a time req to server..and server snd time back to client

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <string.h>

int main()
{
    int port=5566;
    char *ip="127.0.0.1";

    int sockfd=socket(AF_INET,SOCK_DGRAM,0);
    struct sockaddr_in server_addr;

    server_addr.sin_family=AF_INET;
    server_addr.sin_port=htons(port);
    server_addr.sin_addr.s_addr=inet_addr(ip);
    socklen_t addr_size=sizeof(server_addr);

    char buffer[1024];
    sendto(sockfd, buffer, strlen(buffer), 0, (struct sockaddr*)&server_addr,addr_size);
    
    
    printf("Sending time request..\n");
    ssize_t n=recvfrom(sockfd,buffer,sizeof(buffer),0,NULL,NULL);
    buffer[n]='\0';
    
    printf("Time : %s\n",buffer);

    close(sockfd);



}