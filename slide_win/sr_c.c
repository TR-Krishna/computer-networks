#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>

#define win_size 3

int main()
{

    int port=5566;
    char *ip="127.0.0.1";

    struct sockaddr_in server_addr,client_addr;
    int sockfd=socket(AF_INET,SOCK_DGRAM,0);

    server_addr.sin_addr.s_addr=inet_addr(ip);
    server_addr.sin_port=htons(port);
    server_addr.sin_family=AF_INET;

    struct timeval tv={2,0};
    setsockopt(sockfd,SOL_SOCKET,SO_RCVTIMEO,&tv,sizeof(tv));

    int recv[10]={0};
    socklen_t addr_size=sizeof(server_addr);
    char buffer[1024];

    int base=0;
    while(base<10)
    {
        for(int i=0;i<win_size && base+i<10;i++)
        {
            int seq=base+i;
            if(!recv[seq])
            {
                sprintf(buffer,"%d",seq);
                sendto(sockfd,buffer,sizeof(buffer),0,(struct sockaddr*)&server_addr,addr_size);
                printf("Client : Sent packet %d\n",seq);
            }
        }

        for (int i = 0; i < win_size; i++) {
            int n = recvfrom(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr *)&server_addr, &addr_size);
            if (n < 0) continue;

            buffer[n] = '\0';
            char type[10];
            int pkt;
            sscanf(buffer, "%s %d", type, &pkt);

            if (strcmp(type, "ACK") == 0) {
                recv[pkt] = 1;
                printf("Client: Received ACK for packet %d\n", pkt);
            } else if (strcmp(type, "NACK") == 0) {
                recv[pkt] = 0;  // Mark for retransmission
                printf("Client: Received NACK for packet %d\n", pkt);
            }
        }

        // Slide window
        while (recv[base] && base < 10)
            base++;

        sleep(1);
    }

}




















