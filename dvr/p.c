#include <stdio.h>

struct node
{
    int dist[10];
    int next[10];
}route[20];


int main()
{

    int n,dm[10][10];

    printf("Enter no. of nodes: ");
    scanf("%d",&n);

    printf("Enter distance matrix: ");
    for(int i=0;i<n;i++)
    {
        for(int j=0;j<n;j++)
        {
            scanf("%d",&dm[i][j]);
            if(i==j)
            {
                dm[i][j]=0;
            }
            route[i].dist[j]=dm[i][j];
            route[i].next[j]=j;

        }
    }


    int flag=0;
    do
    {
        flag=0;
        for(int i=0;i<n;i++)
        {
            for(int j=0;j<n;j++)
            {
                for(int k=0;k<n;k++)
                {
                    int newdist=route[i].dist[k]+route[k].dist[j];
                    if(newdist<route[i].dist[j])
                    {
                        route[i].dist[j]=newdist;
                        flag=1;
                        route[i].next[j]=route[i].next[k];
                    }
                }
            }
        }
    } while (flag);

    for(int i=0;i<n;i++)
    {
        printf("Routing table for %c\n",i+65);
        printf("Dest\tNext Hop\t\tDistance\n");
        for(int j=0;j<n;j++)
        {
            printf("%c\t%c\t\t%d\n",j+65,route[i].next[j]+65,route[i].dist[j]);
        }
    }
    return 0;
}