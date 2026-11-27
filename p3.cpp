#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Edge
{
    int u, v, weight;
};

bool compare(Edge a, Edge b)
{
    return a.weight < b.weight;
}

int findParent(vector<int>& parent, int x)
{
    if (parent[x] != x)
        parent[x] = findParent(parent, parent[x]);

    return parent[x];
}

void unionSet(vector<int>& parent, vector<int>& rank, int x, int y)
{
    x = findParent(parent, x);
    y = findParent(parent, y);

    if (rank[x] < rank[y])
        parent[x] = y;

    else if (rank[x] > rank[y])
        parent[y] = x;

    else
    {
        parent[y] = x;
        rank[x]++;
    }
}

int main()
{
    int V, E;

    cout << "Enter vertices and edges: ";
    cin >> V >> E;

    vector<Edge> edges(E);
    vector<int> parent(V), rank(V, 0);

    cout << "Enter source, destination and weight:\n";
    for (int i = 0; i < E; i++)
        cin >> edges[i].u >> edges[i].v >> edges[i].weight;

    for (int i = 0; i < V; i++)
        parent[i] = i;

    sort(edges.begin(), edges.end(), compare);

    int cost = 0, count = 0;

    cout << "Edges in MST:\n";

    for (Edge e : edges)
    {
        if (findParent(parent, e.u) != findParent(parent, e.v))
        {
            cout << e.u << " - " << e.v
                 << " : " << e.weight << endl;

            cost += e.weight;
            unionSet(parent, rank, e.u, e.v);
            count++;

            if (count == V - 1)
                break;
        }
    }

    if (count == V - 1)
        cout << "Minimum cost: " << cost;
    else
        cout << "Graph is disconnected";

    return 0;
}