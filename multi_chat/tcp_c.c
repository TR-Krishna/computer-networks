#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int port=5566;
    char *ip="127.0.0.1";

    struct sockaddr_in server_addr,client_addr;
    int sockfd=socket(AF_INET,SOCK_STREAM,0);
    socklen_t addr_size;

    server_addr.sin_family=AF_INET;
    server_addr.sin_port=htons(port);
    server_addr.sin_addr.s_addr=inet_addr(ip);

    if(connect(sockfd,(struct sockaddr*)&server_addr,sizeof(server_addr))==-1)
    {
        printf("Connection not established\n");
        exit(1);
    }

    pthread_t thread1;
    char buffer[1024];
    char reply[1024];

    while(1)
    {
        printf("Client : ");
        fgets(buffer,sizeof(buffer),stdin);
        send(sockfd,buffer,sizeof(buffer),0);
        printf("\n");

        // int n=recv(sockfd,buffer,sizeof(buffer),0);
        // reply[n]='\0';
        // printf("Reply : %s\n",reply);

        

    }
    
    close(sockfd);


}

