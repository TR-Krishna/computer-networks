#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>

int main()
{
    int port=5566;
    char *ip="127.0.0.1";

    struct sockaddr_in server_addr,client_addr;
    int sockfd=socket(AF_INET,SOCK_DGRAM,0);
    
    socklen_t addr_size=sizeof(client_addr);
    server_addr.sin_addr.s_addr=inet_addr(ip);
    server_addr.sin_family=AF_INET;
    server_addr.sin_port=htons(port);

    if(bind(sockfd,(struct sockaddr*)&server_addr,sizeof(server_addr))==-1)
    {
        printf("Bind error\n");
        exit(1);
    }

    printf("Listening...\n");

    char buffer[1024];
    int n=recvfrom(sockfd,buffer,sizeof(buffer),0,(struct sockaddr*)&client_addr,&addr_size);
    buffer[n]='\0';
    printf("Receievd data : %s",buffer);

    int vow=0;
    for(int i=0;i<strlen(buffer);i++)
    {
        if(buffer[i]=='a'||buffer[i]=='e'||buffer[i]=='i'||buffer[i]=='o'||buffer[i]=='u')
        {
            vow++;
        }
    }

    printf("No of vowels: %d\n",vow);
    close(sockfd);


}