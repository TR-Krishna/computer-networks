#include <stdio.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>


int main()
{
    int port=5566;
    char *ip="127.0.0.1";

    struct sockaddr_in server_addr,client_addr;
    socklen_t addr_size=sizeof(client_addr);
    int sockfd=socket(AF_INET,SOCK_DGRAM,0);

    server_addr.sin_addr.s_addr=inet_addr(ip);
    server_addr.sin_family=AF_INET;
    server_addr.sin_port=htons(port);

    if(bind(sockfd,(struct sockaddr*)&server_addr,sizeof(server_addr))==-1)
    {
        printf("Bind Error\n");
        exit(1);
    }
    printf("Listeninig...\n");

    char buffer[1024];

 

    while(1)
    {
        int n=recvfrom(sockfd,buffer,sizeof(buffer),0,(struct sockaddr*)&client_addr,&addr_size);

        char reply[1024];
        buffer[n]='\0';
        printf("Teacher : %s",buffer);
        
        printf("Enter reply : ");
        fgets(reply,sizeof(reply),stdin);
        sendto(sockfd,reply,sizeof(reply),0,(struct sockaddr*)&client_addr,addr_size);

    
        
    }
    close(sockfd);
    



}