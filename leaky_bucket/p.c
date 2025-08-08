#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define pkcount 10

int main()
{
    srand(time(NULL));

    int bsize,rsize=0,ttt=0,op;
    int rate;

    printf("Enter o/p rate : ");
    scanf("%d",&rate);

    printf("Enter bsize : ");
    scanf("%d",&bsize);

    int p[pkcount];

    for(int i=0;i<pkcount;i++)
    {
        p[i]=(rand()%4+1)*10;
    }

    int i=0;
    while(i<pkcount || rsize>0)
    {
        if(i<pkcount)
        {
            if(p[i]+rsize>bsize)
            {
                printf("Packet %d overflow\n",p[i]);
            }

            else
            {
                rsize += p[i];
                printf("Packet %d transmitted\n",p[i]);
                printf("Remaining bytes to transmit :%d\n",rsize);
            }
            i++;
        }
        
        ttt=(rand()%4+1)*10;
        printf("time for transmission :%d\n",ttt);

        for(int t=0;t<ttt;t+=10)
        {
            if(rsize)
            {
                if(rsize<=rate)
                {
                    op=rsize;
                    rsize=0;
                }
                else{
                    op=rate;
                    rsize-=rate;
                }

                printf("Paxkets to transmit :%d\n",op);
                printf("Remaining bytes to transmit :%d\n",rsize);
            }

            else{
                 
                printf("Remaining time to transmit :%d\n",ttt-t);
                printf("No packets to transmit\n");
            }
        }


    }
}