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
    int sockfd=socket(AF_INET,SOCK_STREAM,0);

    server_addr.sin_addr.s_addr=inet_addr(ip);
    server_addr.sin_port=htons(port);
    server_addr.sin_family=AF_INET;

    socklen_t addr_size=sizeof(client_addr);

    if(bind(sockfd,(struct sockaddr*)&server_addr,sizeof(server_addr))==-1)
    {
        printf("Bind Error\n");
        exit(1);
    }

    if(listen(sockfd,2)==-1)
    {
        printf("Not Listening...\n");
        exit(1);
    }

    printf("Listening...\n");

    char buffer[1024];
    
    int n=accept(sockfd,(struct sockaddr*)&client_addr,&addr_size);
    int len=recv(n,buffer,sizeof(buffer),0);
    buffer[len]='\0';

    printf("Server : %s\n",buffer);   
    FILE *f=fopen(buffer,"r");
    char reply[1024];
    
    if (f == NULL) {
    printf("File not found\n");
} else {
    printf("File found\n");
    while (fgets(buffer, strlen(buffer), f) != NULL) {
        printf("Server : %s\n", buffer);
        
    }
    fclose(f);
   
}
printf("Server : %s\n",buffer);
send(n,buffer,strlen(buffer),0);

    
    close(sockfd);


}