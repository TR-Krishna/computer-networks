#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <sys/time.h>

int main()
{
    int port=5566;
    char *ip="127.0.0.1";

    struct sockaddr_in server_addr;
    int sockfd=socket(AF_INET,SOCK_DGRAM,0);
    socklen_t addr_Size;

    server_addr.sin_addr.s_addr=inet_addr(ip);
    server_addr.sin_port=htons(port);
    server_addr.sin_family=AF_INET;

    char buffer[1024];
    printf("Enter data : ");
    fgets(buffer,sizeof(buffer),stdin);
    buffer[strcspn(buffer, "\n")] = '\0';
    sendto(sockfd,buffer,strlen(buffer),0,(struct sockaddr *)&server_addr,sizeof(server_addr));

    close(sockfd);


}