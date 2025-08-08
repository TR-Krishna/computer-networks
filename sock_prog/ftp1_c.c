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
    int sockfd=socket(AF_INET,SOCK_STREAM,0);

    server_addr.sin_addr.s_addr=inet_addr(ip);
    server_addr.sin_port=htons(port);
    server_addr.sin_family=AF_INET;

    // socklen_t addr_size=sizeof();

    if(connect(sockfd,(struct sockaddr*)&server_addr,sizeof(server_addr))==-1)
    {
        printf("No Connection\n");
        exit(1);
    }

    char buffer[1024];
    printf("Enter file name : ");
    fgets(buffer,sizeof(buffer),stdin);
    buffer[strcspn(buffer, "\n")] = '\0'; 

    send(sockfd,buffer,sizeof(buffer),0);

    int len;
    sleep(10);
    len = recv(sockfd, buffer, strlen(buffer),0);
        //    buffer[len] = '\0';
        printf("Server : %s\n", buffer);
    

    close(sockfd);


}