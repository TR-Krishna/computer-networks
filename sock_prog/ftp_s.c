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

    if(bind(sockfd,(struct sockaddr*)&server_addr,sizeof(server_addr))==-1)
    {
        printf("Connection not established\n");
        exit(1);
    }

    if(listen(sockfd,2)==-1)
    {
        printf("Not Listening\n");
        exit(1);
    }

    printf("Listeing..\n");

    socklen_t addr_size=sizeof(client_addr);
    int newsock=accept(sockfd,(struct sockaddr *)&client_addr,&addr_size);
    if(newsock==-1)
    {
        printf("Connection error\n");
        exit(1);
    }


    char buffer[1024];
    FILE *f;
    char response[1024];

    while(1)
    {
        int n=recv(newsock,buffer,sizeof(buffer)-1,0);
        buffer[n] = '\0';
        printf("Client requested: %s\n", buffer);
        f = fopen(buffer, "r");
        if (f) {
            fread(response, 1, sizeof(response), f);
            fclose(f);
            snprintf(buffer, sizeof(buffer), "PID: %d\n", getpid());
        } else {
            snprintf(buffer, sizeof(buffer), "PID: %d\nFile not found.", getpid());
        }
        send(newsock, buffer, strlen(buffer), 0);
      
    }
    close(sockfd);

    
}
