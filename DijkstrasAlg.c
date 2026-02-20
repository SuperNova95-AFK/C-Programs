#include <limits.h>
#include <stdio.h>

#define V 5

int FindMin(int dist[], int included[])
{
  int min = INT_MAX, min_index;
  
  for(int v = 0; v < V; v++)
  {
    if(included[v] == 0 && dist[v] <= min)
    {
      min = dist[v];
      min_index = v;
    }
  }
  return min_index;
}

void printsol(int dist[])
{
  printf("Vertex \t Distance from souce\n");
  for (int i = 0; i < V; i++)
  {
    printf("%d \t \t %d\n", i, dist[i]);
  }
}

void Dij(int graph[V][V], int src)
{
    int dist[V];
    int included[V];

    for (int i = 0; i < V; i++) {
        dist[i] = INT_MAX;
        included[i] = 0;
    }

    dist[src] = 0;

    for (int count = 0; count < V - 1; count++) {
        int u = FindMin(dist, included);

        included[u] = 1;

        for (int v = 0; v < V; v++) {
            if (!included[v] && graph[u][v]
                && dist[u] != INT_MAX
                && dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
            }
        }
    }

    printsol(dist);
}

int main()
{
  int graph[V][V] = {
    {0,1,4,6,1},
    {1,0,0,2,0},
    {4,0,0,0,1},
    {6,2,0,0,5},
    {1,0,1,5,0}};
  
  Dij(graph, 0);
  return 0;
}
