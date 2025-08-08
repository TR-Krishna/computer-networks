#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <string.h>

void get_mac(char *result)
{
    FILE *f;
    char path[1024];
    char buffer[1024];
    char mac[30]="MAC: Not Found";
    char ip[30]="IP: Not Found";;

    f=popen("ifconfig eth0","r");
    while (fgets(path, sizeof(path), f) != NULL)
    {
        if (strstr(path, "inet ") && !strstr(path, "inet6"))
        {
            sscanf(path, " inet %s", ip + 4);  // Fill after "IP:"
            strncpy(ip, "IP: ", 4);
        }
        else if (strstr(path, "ether"))
        {
            sscanf(path, " ether %s", mac + 5); // Fill after "MAC:"
            strncpy(mac, "MAC: ", 5);
        }
    }
    pclose(f);


    printf("%s\n",buffer);
    sprintf(result,"%s\n%s\n",ip,mac);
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

    char buffer[1024];

    if(bind(sockfd,(struct sockaddr*)&server_addr,sizeof(server_addr))==-1)
    {
        printf("Bind Error\n");
        exit(1);
    }

    if(listen(sockfd,2)==-1)
    {
        printf("Not Listening\n");
        exit(1);
    }

    printf("Listening...\n");
    int newsock=accept(sockfd,(struct sockaddr*)&client_addr,&addr_size);
    if(newsock==-1)
    {
        printf("Not accepting\n");
        exit(1);
    }
    
    int bytes = recv(newsock, buffer, sizeof(buffer) - 1, 0);
    if (bytes > 0)
        buffer[bytes] = '\0';
    
   
    
    // printf("Server : %s\n",buffer);
    get_mac(buffer);
    printf("Server : %s\n",buffer);
    send(newsock,buffer,sizeof(buffer),0);

    close(sockfd);


}