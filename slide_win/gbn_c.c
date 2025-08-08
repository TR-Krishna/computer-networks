#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>

#define total_pkt 10
#define win_size 3

int main()
{
    int port = 5566;
    char *ip = "127.0.0.1";

    char buffer[1024];
    struct sockaddr_in server_addr;
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr(ip);

    socklen_t addr_size = sizeof(server_addr);

    int base = 0, next_seq = 0, ack;
    struct timeval tv = {2, 0};
    setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));

    while (base < total_pkt)
    {
        // Send packets in the window
        while (next_seq < base + win_size && next_seq < total_pkt)
        {
            sprintf(buffer, "%d", next_seq);
            sendto(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr *)&server_addr, addr_size);
            printf("Client: Sent packet %d\n", next_seq);
            next_seq++;
        }

        // Wait for ACK
        int n = recvfrom(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr *)&server_addr, &addr_size);
        if (n < 0)
        {
            printf("Client: Timeout! Resending from packet %d\n", base);
            next_seq = base; // Go back to base and resend
        }
        else
        {
            buffer[n] = '\0';
            ack = atoi(buffer);
            printf("Client: Received ACK for packet %d\n", ack);
            if (ack >= base)
                base = ack + 1; // Slide window
        }

        sleep(1);
    }

    close(sockfd);
    return 0;
}

 