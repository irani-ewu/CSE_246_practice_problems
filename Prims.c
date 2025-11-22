#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
#include<limits.h>

#define max 100

struct Node
{
    int vertex;
    int weight;
    struct Node* next;
};

struct Node* adjList[max];// It is an array of pointers, pointing to the nodes
struct Node* CreateNode(int v, int w);
void addEdge(int u, int v, int w);
void printList(int vertex);

int main()
{
    int vertex = 4;

    addEdge(0,1,4);
    addEdge(0,2,3);
    addEdge(0,3,2);
    addEdge(1,2,4);
    addEdge(2,3,5);

    /* Let's print the adjacency List. Means which vertices are connected
    to each other */

    printList(vertex);

    //Applying Prim's Algorithm for having a Minimum Spanning Tree

    int key[vertex],parent[vertex];
    bool visited[vertex];

    //Initializing three parameters

    for(int i=0; i<vertex; i++) 
    {
        key[i]=INT_MAX;
        parent[i]=-1;
        visited[i]=false;
    }
    key[0]=0;

    // Loop runs for (V-1) edges

    for (int i=0; i<(vertex-1); i++)
    {
        int min = INT_MAX, u=-1;

	// Find the unvisited vertex with lowest key

        for(int v=0; v<vertex; v++)
        {
            if(visited[v]==false && key[v]<min)
            {
                min = key[v];
                u=v;
            }
        }
        visited[u] = true;

	// Trace all the neighbors of just visited vertex "u" and update their keys

        struct Node* temp;
        temp = adjList[u];

        while(temp!=NULL)
        {
            int v = temp->vertex;
            int w = temp->weight;

            if(visited[v]==false && w<key[v])
            {
                key[v]=w;
                parent[v]=u;
            }
            temp = temp->next;
        }

    }
    // Print MST

    for(int i=1; i<vertex; i++)
    {
        printf("%d-%d : %d\n",parent[i],i,key[i]);
    }

}

struct Node* CreateNode(int v, int w)
{
    struct Node* newNode;
    newNode = (struct Node*) malloc (sizeof(struct Node));

    newNode->vertex = v;
    newNode->weight = w;
    newNode->next = NULL;

return newNode;
}

void addEdge(int u, int v, int w)
{
    struct Node* newNode;
    newNode = CreateNode(v,w);

    newNode->next = adjList[u];
    adjList[u] = newNode;

    /* As it is a undirected graph, we need to consider edge
     u->v and v->u as well*/

    newNode = CreateNode(u,w);

    newNode->next = adjList[v];
    adjList[v] = newNode;
}

void printList(int vertex)
{
    struct Node* ptr;

    for(int i=0; i<vertex; i++)
    {
        ptr = adjList[i];
        printf("%d: ",i);

        while(ptr!=NULL)
        {
            printf("(%d,%d) ",ptr->vertex,ptr->weight);
            ptr = ptr->next;
        }
        printf("\n");
    }
}
