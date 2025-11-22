#include<stdio.h>

struct product
{
    int profit;
    int weight;
    int profit_per_weight;
};

int main()
{
    int nop, capacity, total_profit = 0;

    printf("Number of Products:\n");
    scanf("%d",&nop);

    printf("Capacity in Knapsack:\n");
    scanf("%d",&capacity);

    struct product item[nop];

    //Inputs will be taken via this loop.
    for(int i=0; i<nop; i++)
    {
        scanf("%d %d",&item[i].weight,&item[i].profit);
        item[i].profit_per_weight = item[i].profit/item[i].weight;
    }

    //Time for sorting
    for(int i=0; i<nop; i++)
    {
        for(int j=i+1; j<nop; j++)
        {
            struct product temp;
            //Sorting on the basis of the ratio
            //However, sorted the whole array means all 3 params
            if(item[i].profit_per_weight<item[j].profit_per_weight)
            {
                temp = item[j];
                item[j] = item[i];
                item[i] = temp;
            }
        }
    }

    /*for(int i=0; i<nop; i++)
    {
        printf("%d->",item[i].profit_per_weight);
    }*/

    for(int i=0; i<nop; i++)
    {
        if(item[i].weight<=capacity)
        {
            total_profit+=item[i].profit;
            capacity-=item[i].weight;
        }
        else
        {
            total_profit= total_profit+(capacity*item[i].profit_per_weight);
            capacity = 0;
        }
    }

    printf("\n%d",total_profit);


}
