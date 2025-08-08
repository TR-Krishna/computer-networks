#include <stdio.h>

#define max 10
#define inf 1000

int n;
int cost[max][max];

void dij(int src)
{
    int dist[max],visited[max],prev[max];

    for(int i=0;i<n;i++)
    {
        dist[i]=cost[src][i];
        visited[i]=0;

        if(cost[src][i]!=inf && i!=src)
        {
            prev[i]=src;
        }
        else
        {
            prev[i]=-1;
        }
    }

    dist[src]=0;
    visited[src]=1;

    for(int i=0;i<n-1;i++)
    {
        int min=inf,u=-1;

        for(int j=0;j<n;j++)
        {
            if(!visited[j] && dist[j]<min)
            {
                min =dist[j];
                u=j;
            }
        }

        if(u==-1)break;
        visited[u]=1;

        for(int v=0;v<n;v++)
        {
            if(!visited[v] && dist[u]+cost[u][v] < dist[v])
            {
                dist[v]=dist[u]+cost[u][v];
                prev[v]=u;
            }
        }
    }

    for(int i=0;i<n;i++)
    {
        printf("Router info for :%c\n",i+65);
        printf("Dest\t Next Hop \t Dist\n");
        printf("%c\t%c\t\t%d\n",i+66,i+65,dist[i]);
       
    }


}

int main() {
    printf("Enter number of nodes: ");
    scanf("%d", &n);

    printf("Enter cost matrix (use 9999 for INF):\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            scanf("%d", &cost[i][j]);

    for (int i = 0; i < n; i++)
        dij(i);

    return 0;
}

