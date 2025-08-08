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
    socklen_t addr_size=sizeof(server_addr);
    int sockfd=socket(AF_INET,SOCK_DGRAM,0);

    server_addr.sin_addr.s_addr=inet_addr(ip);
    server_addr.sin_family=AF_INET;
    server_addr.sin_port=htons(port);

    char buffer[1024];
    int n=0;

    while(1)
    {
        printf("Student : ");
        fgets(buffer,sizeof(buffer),stdin);
        buffer[strcspn(buffer, "\n")] = '\0';
        sendto(sockfd,buffer,sizeof(buffer),0,(struct sockaddr*)&server_addr,addr_size);

        char reply[1024];
        int n=recvfrom(sockfd,reply,sizeof(buffer),0,(struct sockaddr*)&server_addr,&addr_size);
        printf("Teacher's reply : %s\n",reply);


    }
    close(sockfd);



}