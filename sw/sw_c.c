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
    int sockfd=socket(AF_INET,SOCK_DGRAM,0);

    server_addr.sin_family=AF_INET;
    server_addr.sin_addr.s_addr=inet_addr(ip);
    server_addr.sin_port=htons(port);
    
    int pkcount=0;
    char buffer[1024];

    socklen_t addr_size=sizeof(server_addr);

    while(pkcount<10)
    {
        sprintf(buffer,"%d",pkcount);
        printf("Client : Sending packet %s\n",buffer);
        sendto(sockfd,buffer,sizeof(buffer),0,(struct sockaddr*)&server_addr,addr_size);
        

        sleep(1);
        int n=recvfrom(sockfd,buffer,sizeof(buffer),0,(struct sockaddr*)&server_addr,&addr_size);
        if(n!=0)
        {
            printf("Client : Packet %s ack recieved\n",buffer);
        }
        else
        {
            printf("Client : Resending packet %s\n",buffer);
             sendto(sockfd,buffer,sizeof(buffer),0,(struct sockaddr*)&server_addr,addr_size);
        }

        pkcount++;
    }
    close(sockfd);
   


    


}