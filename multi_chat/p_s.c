#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

void *handle(void *args)
{
    int sockfd=*(int *)args;
    char buffer[1024];
        int n;
        while((n=recv(sockfd,buffer,sizeof(buffer)-1,0))>0)
        {
            buffer[n]='\0';
            printf("Received data : %s ",buffer);
            fflush(stdout);

        }
        return NULL;
        
}

int main()
{
    int port=5566;
    char *ip="127.0.0.1";

    struct sockaddr_in server_addr,client_addr;
    socklen_t addr_size;

    int sockfd=socket(AF_INET,SOCK_STREAM,0);

    server_addr.sin_addr.s_addr=inet_addr(ip);
    server_addr.sin_family=AF_INET;
    server_addr.sin_port=htons(port);

    if(connect(sockfd,(struct sockaddr*)&server_addr,sizeof(server_addr))==-1)
    {
        printf("No Connection\n");
        exit(1);
    }

    pthread_t recv;
    pthread_create(&recv,NULL,handle,&sockfd);
    while(1)
    {
        char buffer[1024];
        printf("Client : ");
        fgets(buffer,strlen(buffer),stdin);
        send(sockfd,buffer,sizeof(buffer),0);
        sleep(1);

        
    }

    close(sockfd);





}