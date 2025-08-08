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
    socklen_t addr_size=sizeof(client_addr);

    server_addr.sin_family=AF_INET;
    server_addr.sin_port=htons(port);
    server_addr.sin_addr.s_addr=inet_addr(ip);

    if(bind(sockfd,(struct sockaddr*)&server_addr,sizeof(server_addr))==-1)
    {
        printf("Bind Error\n");
        exit(1);
    }

    if(listen(sockfd,2)==-1)
    {
        printf("Not Listening\n");
        exit(1);
    }
    printf("Listening...\n");

    if(accept(sockfd,(struct sockaddr*)&client_addr,&addr_size)==-1)
    {
        printf("Not accepting\n");
        exit(1);
    }
    char buffer[1024];
    char reply[1024];
    while(1)
    {
        
        int n=recv(sockfd,buffer,sizeof(buffer),0);
        buffer[n]='\0';
        printf("Receved data : %s",buffer);
        printf("\n");

        
        printf("Server : ");
        fgets(reply,sizeof(reply),stdin);
        send(sockfd,reply,strlen(reply),0);



    }
    close(sockfd);

}

