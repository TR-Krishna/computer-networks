#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define pktcount 10

int main()
{
    int p[10],rate,bsize,rsize=0,ttt,op;

    for(int i=0;i<pktcount;i++)
    {
        p[i]=(rand()%6+1)*10;
    }

    printf("Enter o/p rate: ");
    scanf("%d",&rate);

    printf("Enter bsize: ");
    scanf("%d",&bsize);

    int i=0;
    while(i<pktcount || rsize>0)
    {
        if(i<pktcount)
        {
            if((p[i]+rsize)>bsize)
            {
                printf("Packet %d overflow\n",p[i]);
            }
            else
            {
                rsize+=p[i];
                printf("Incoming packet size: %d\n",p[i]);
                printf("Bytes remaining to transmit : %d\n",rsize);
            }
            ++i;
        }
        ttt=(rand()%4+1)*10;
        printf("Time to transmission : %d\n",ttt);

        for(int i=0;i<=ttt;i+=10)
        {
            sleep(1);
            
            if(rsize)
            {
                if(rsize<=rate)
                {
                    op=rsize;
                    rsize=0;
                }
                else
                {
                    op=rate;
                    rsize-=rate;
                }

                printf("Packet to transmits :%d\n",op);
                printf("Bytes remainig to transmit : %d\n",rsize);
            }
            else
            {
                printf("Time left %d\n",ttt-i);
                printf("no packets to transmit!\n");
            }
        }
    }

}