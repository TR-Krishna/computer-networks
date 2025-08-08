#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

void *rechandle(void *args)
{
    int sockfd=*(int *)args;
    char buffer[1024];
    int n;
    while((n=recv(sockfd,buffer,sizeof(buffer)-1,0))>0)
    {
        buffer[n]='\0';
        printf("Message from another client:%s \n",buffer);
    }

    return NULL;
}

int main()
{
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[1024];
    int port=5566;
    char *ip="127.0.0.1";

    sockfd=socket(AF_INET,SOCK_STREAM,0);
    server_addr.sin_addr.s_addr=inet_addr(ip);
    server_addr.sin_port=htons(port);
    server_addr.sin_family=AF_INET;

    if(connect(sockfd,(struct sockaddr*)&server_addr,sizeof(server_addr))==-1)
    {
        printf("Connection error\n");
        exit(1);
    }

    pthread_t thread;
    pthread_create(&thread,NULL,rechandle,&sockfd);
    while(1)
    {
        printf("Enter data : ");
        fgets(buffer,sizeof(buffer),stdin);
        send(sockfd,buffer,strlen(buffer),0);
    }

    close(sockfd);
    return 0;


}
