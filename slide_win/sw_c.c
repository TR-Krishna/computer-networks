#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <string.h>

int main()
{
    int port=5566;
    char *ip="127.0.0.1";

    struct sockaddr_in server_addr,client_addr;
    int sockfd=socket(AF_INET,SOCK_DGRAM,0);
    struct timeval tv = {2, 0};  // 2 second timeout
    setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));

    server_addr.sin_family=AF_INET;
    server_addr.sin_addr.s_addr=inet_addr(ip);
    server_addr.sin_port=htons(port);
     char buffer[1024];

    int pkcount=1;
    while(pkcount<=5)
    {
        sprintf(buffer,"%d",pkcount);
        printf("Client : sending packet %s\n",buffer);
        sendto(sockfd,buffer,strlen(buffer),0,(struct sockaddr*)&server_addr,sizeof(server_addr));

        socklen_t addr_size=sizeof(server_addr);
        int rec=recvfrom(sockfd,buffer,sizeof(buffer),0,(struct sockaddr*)&server_addr,&addr_size);
        buffer[rec]='\0';
        if(rec<0)
        {
            printf("Client :  Timeout...Sending packet again\n");
        }
        
        else{
            buffer[rec]='\0';
            printf("Client : Received ack from packet %s\n",buffer);
            pkcount++;
        }
        sleep(1);
    }

    close(sockfd);




    


}