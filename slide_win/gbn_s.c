#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>

#define total_pkt 10

int main()
{
    int port = 5566;
    char *ip = "127.0.0.1";

    char buffer[1024];
    struct sockaddr_in server_addr, client_addr;
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr(ip);

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1)
    {
        perror("Bind failed");
        exit(1);
    }

    printf("Server: Listening...\n");

    socklen_t addr_size = sizeof(client_addr);
    int expected_pkt = 0;

    while (expected_pkt < total_pkt)
    {
        int n = recvfrom(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr *)&client_addr, &addr_size);
        if (n < 0) continue;

        buffer[n] = '\0';
        int pkt_num = atoi(buffer);

        if (pkt_num == expected_pkt)
        {
            printf("Server: Received expected packet %d\n", pkt_num);

            // Simulate ACK loss randomly
            if (rand() % 4 == 0)
            {
                printf("Server: Simulating ACK loss for packet %d\n", pkt_num);
                continue;
            }

            sprintf(buffer, "%d", pkt_num);
            sendto(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr *)&client_addr, addr_size);
            printf("Server: Sent ACK for packet %s\n", buffer);
            expected_pkt++;
        }
        else
        {
            printf("Server: Received (duplicate) packet %d \n", pkt_num);
        }
    }

    close(sockfd);
    return 0;
}

