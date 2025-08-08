//SERVER-SIDE
//Client sends a time req to server..and server snd time back to client

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <string.h>
#include <time.h>

int main()
{
    int port=5566;
    char *ip="127.0.0.1";

    int sockfd=socket(AF_INET,SOCK_DGRAM,0);
    struct sockaddr_in server_addr,client_addr;
    char buffer[1024];

    server_addr.sin_family=AF_INET;
    server_addr.sin_port=htons(port);
    server_addr.sin_addr.s_addr=inet_addr(ip);
    socklen_t addr_size;
    addr_size=sizeof(client_addr);

    if(bind(sockfd,(struct sockaddr*)&server_addr,sizeof(server_addr))==-1)
    {
        printf("Bind Error\n");
        exit(1);
    }
    printf("Request recieved\n");

    recvfrom(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr*)&client_addr,&addr_size);

    size_t size;
    time_t now=time(NULL);
    struct tm *t =localtime(&now);
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", t);

    
    sendto(sockfd,buffer,strlen(buffer),0,(struct sockaddr*)&client_addr,addr_size);
    // buffer[n]='\0';

    close(sockfd);
}
