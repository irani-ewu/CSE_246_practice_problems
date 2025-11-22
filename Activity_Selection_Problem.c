#include<stdio.h>

struct A_time
{
    int begin;
    int end
};

int main()
{
    int noA ,max_noA = 0;;
    printf("Enter the number of Activities:\n");
    scanf("%d",&noA);

    struct A_time time[noA];

    printf("Enter the begin and end time:\n");
    for(int i=0; i<noA; i++)
    {
        scanf("%d %d",&time[i].begin,&time[i].end);
    }
    //sorting on the basis of end time
    for(int i=0; i<noA; i++)
    {
        struct A_time temp;
        for(int j=i+1; j<noA; j++)
        {
            if(time[i].end>time[j].end)
            {
                temp = time[j];
                time[j] = time[i];
                time[i] = temp;
            }
        }
    }

    int last=0;
    printf("(%d %d)\n",time[0].begin,time[0].end);
    max_noA = 1;


    for(int i=1; i<noA; i++)
    {
        if(time[last].end <= time[i].begin)
        {
            printf("(%d %d)\n",time[i].begin,time[i].end);
            max_noA++;
            last = i;
        }
    }
    printf("Maximum Number of Activity:%d",max_noA);

}
