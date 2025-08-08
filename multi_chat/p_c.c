#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

int c[2];

void *handle(void *args)
{
    char buffer[1024];
    int sockfd=*(int *)args;
    int n;
    
    while((n=recv(sockfd,buffer,sizeof(buffer),0))>0)
    {
        buffer[n]='\0';
       

        for(int i=0;i<2;i++)
        {
            if(sockfd!=sockfd && c[i]!=0)
            {
                //printf("Enter message: ");
                //fgets(buffer,sizeof(buffer),stdin);
                send(sockfd,buffer,strlen(buffer),0);
            }
        }
    }
    return NULL;


}

int main()
{
    int port=5566;
    char *ip="127.0.0.1";

    struct sockaddr_in server_addr,client_addr;
    socklen_t addr_size=sizeof(client_addr);

    int sockfd=socket(AF_INET,SOCK_STREAM,0);

    server_addr.sin_addr.s_addr=inet_addr(ip);
    server_addr.sin_family=AF_INET;
    server_addr.sin_port=htons(port);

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

    int client1=accept(sockfd,(struct sockaddr*)&client_addr,&addr_size);
    if(client1==-1)
    {
        printf("Client 1 connection failed\n");
        exit(1);
    }
    printf("Client 1 connected\n");

    int client2=accept(sockfd,(struct sockaddr*)&client_addr,&addr_size);
    if(client2==-1)
    {
        printf("Client 2 connection failed\n");
        exit(1);
    }
    printf("Client 2 connected\n");

    pthread_t thread1,thread2;

    pthread_create(&thread1,NULL,handle,&client1);
    pthread_create(&thread2,NULL,handle,&client2);

    pthread_join(thread1,NULL);
    pthread_join(thread2,NULL);

    close(sockfd);
    return 0;

}