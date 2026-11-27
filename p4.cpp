#include <iostream>
#include <vector>
#include <climits>
using namespace std;

struct Edge
{
    int u, v, weight;
};

void bellmanFord(vector<Edge>& edges, int V, int source)
{
    vector<long long> dist(V, LLONG_MAX);

    dist[source] = 0;

    for (int i = 1; i < V; i++)
    {
        for (Edge e : edges)
        {
            if (dist[e.u] != LLONG_MAX &&
                dist[e.u] + e.weight < dist[e.v])
            {
                dist[e.v] = dist[e.u] + e.weight;
            }
        }
    }

    // Detect negative weight cycle
    for (Edge e : edges)
    {
        if (dist[e.u] != LLONG_MAX &&
            dist[e.u] + e.weight < dist[e.v])
        {
            cout << "Negative weight cycle detected";
            return;
        }
    }

    cout << "Vertex\tDistance\n";

    for (int i = 0; i < V; i++)
    {
        cout << i << "\t";

        if (dist[i] == LLONG_MAX)
            cout << "INF";
        else
            cout << dist[i];

        cout << endl;
    }
}

int main()
{
    int V, E, source;

    cout << "Enter vertices and edges: ";
    cin >> V >> E;

    vector<Edge> edges(E);

    cout << "Enter source, destination and weight:\n";

    for (int i = 0; i < E; i++)
        cin >> edges[i].u >> edges[i].v >> edges[i].weight;

    cout << "Enter source vertex: ";
    cin >> source;

    bellmanFord(edges, V, source);

    return 0;
}