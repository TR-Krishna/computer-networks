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
    
    socklen_t addr_size=sizeof(server_addr);
    server_addr.sin_addr.s_addr=inet_addr(ip);
    server_addr.sin_family=AF_INET;
    server_addr.sin_port=htons(port);

    char buffer[1024];
    printf("Enter data: ");
    fgets(buffer,sizeof(buffer),stdin);

    sendto(sockfd,buffer,sizeof(buffer),0,(struct sockaddr*)&server_addr,addr_size);
    close(sockfd);

    


}