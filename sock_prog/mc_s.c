#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <arpa/inet.h>

int c[2];

void *handle(void *args)
{
    int sockfd=*(int *)args;
    char buffer[1024];
    int n;

    while((n=recv(sockfd,buffer,sizeof(buffer),0))>=0)
    {
        buffer[n]='\0';
        printf("Recieved data: %s \n",buffer);

        for(int i=0;i<2;i++)
        {
            if( c[i]!=sockfd)
            {
                send(sockfd,buffer,strlen(buffer),0);
            }
        }
    }
    close(sockfd);
}

int main()
{
    int port=5566;
    char *ip="127.0.0.1";

    struct sockaddr_in server_addr,client_addr;
    socklen_t addr_size;
    char buffer[1024];

    int sockfd=socket(AF_INET,SOCK_STREAM,0);

    server_addr.sin_family=AF_INET;
    server_addr.sin_port=htons(port);
    server_addr.sin_addr.s_addr=inet_addr(ip);

    if(bind(sockfd,(struct sockaddr*)&server_addr,sizeof(server_addr))==-1)
    {
        printf("Bind Error\n");
        exit(1);
    }

    if(listen(sockfd,2)==-1)
    {
        printf("Not Listening..\n");
        exit(1);
    }
    printf("Listening...\n");

    addr_size=sizeof(client_addr);
    int newsock1=accept(sockfd,(struct sockaddr*)&client_addr,&addr_size);
    printf("Client1 connected\n");
    int newsock2=accept(sockfd,(struct sockaddr*)&client_addr,&addr_size);
    printf("Client2 connected\n");
    pthread_t thread1,thread2;
    pthread_create(&thread1,NULL,handle,&newsock1);
    pthread_create(&thread2,NULL,handle,&newsock2);    

    pthread_join(thread1,NULL);
    pthread_join(thread2,NULL);

    
    close(sockfd);

}