#include <iostream>
using namespace std;

#define INF 99999

struct Edge
{
    int u, v, weight;
};

void bellmanFord(Edge edges[], int V, int E, int source)
{
    int* dist = new int[V];

    for (int i = 0; i < V; i++)
        dist[i] = INF;

    dist[source] = 0;

    for (int i = 1; i < V; i++)
    {
        for (int j = 0; j < E; j++)
        {
            Edge e = edges[j];

            if (dist[e.u] != INF &&
                dist[e.u] + e.weight < dist[e.v])
            {
                dist[e.v] = dist[e.u] + e.weight;
            }
        }
    }

    // Detect negative weight cycle
    for (int j = 0; j < E; j++)
    {
        Edge e = edges[j];

        if (dist[e.u] != INF &&
            dist[e.u] + e.weight < dist[e.v])
        {
            cout << "Negative weight cycle detected";
            delete[] dist;
            return;
        }
    }

    cout << "Vertex\tDistance\n";

    for (int i = 0; i < V; i++)
    {
        cout << i << "\t";

        if (dist[i] == INF)
            cout << "INF";
        else
            cout << dist[i];

        cout << endl;
    }

    delete[] dist;
}

int main()
{
    int V, E, source;

    cout << "Enter vertices and edges: ";
    cin >> V >> E;

    Edge* edges = new Edge[E];

    cout << "Enter source, destination and weight:\n";

    for (int i = 0; i < E; i++)
        cin >> edges[i].u >> edges[i].v >> edges[i].weight;

    cout << "Enter source vertex: ";
    cin >> source;

    bellmanFord(edges, V, E, source);

    delete[] edges;

    return 0;
}
