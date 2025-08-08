#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <arpa/inet.h>


int main()
{
    int sockfd;
    struct sockaddr_in server_addr,client_addr;
    sockfd=socket(AF_INET,SOCK_STREAM,0);

    int port=5566;
    char *ip="127.0.0.1";

    server_addr.sin_family=AF_INET;
    server_addr.sin_port=htons(port);
    server_addr.sin_addr.s_addr=inet_addr(ip);

    if(connect(sockfd,(struct sockaddr*)&server_addr,sizeof(server_addr))==-1)
    {
        printf("Connection not established\n");
        exit(1);
    }

    socklen_t addr_size=sizeof(client_addr);
    char buffer[1024];
    FILE *f;

    printf("Enter file name : ");
    // fgets(buffer,sizeof(buffer),stdin);
    scanf("%s", buffer);
    printf("%s\n",buffer);
    send(sockfd,buffer,strlen(buffer),0);
    int n=recv(sockfd,buffer,sizeof(buffer),0);
    buffer[n]='\0';
    printf("server reply :%s \n",buffer);
    close(sockfd);


}
