#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Structure to represent an edge
struct Edge {
    int src, dest, cost;
};

// Compare edges based on cost
bool compareEdges(Edge a, Edge b) {
    return a.cost < b.cost;
}

// Disjoint Set (Union-Find) structure
int findParent(int node, vector<int>& parent) {
    if (parent[node] == node)
        return node;
    return parent[node] = findParent(parent[node], parent);
}

void unionSets(int u, int v, vector<int>& parent, vector<int>& rank) {
    u = findParent(u, parent);
    v = findParent(v, parent);

    if (rank[u] < rank[v])
        parent[u] = v;
    else if (rank[v] < rank[u])
        parent[v] = u;
    else {
        parent[v] = u;
        rank[u]++;
    }
}

// Kruskal’s Algorithm
void kruskalMST(vector<Edge>& edges, int V) {
    sort(edges.begin(), edges.end(), compareEdges);

    vector<int> parent(V);
    vector<int> rank(V, 0);
    for (int i = 0; i < V; i++)
        parent[i] = i;

    vector<Edge> result;
    int totalCost = 0;

    for (Edge e : edges) {
        int uParent = findParent(e.src, parent);
        int vParent = findParent(e.dest, parent);

        // If they belong to different sets, include the edge
        if (uParent != vParent) {
            result.push_back(e);
            totalCost += e.cost;
            unionSets(uParent, vParent, parent, rank);
        }
    }

    // Display the MST
    cout << "\nEdges in the Minimum Cost Network:\n";
    for (auto e : result)
        cout << "Office " << e.src << " -- " << e.dest << "  Cost: " << e.cost << endl;

    cout << "\nMinimum Total Cost to Connect Offices: " << totalCost << endl;
}

// Main Function
int main() {
    int V, E;
    cout << "Enter number of offices: ";
    cin >> V;
    cout << "Enter number of possible connections: ";
    cin >> E;

    vector<Edge> edges(E);
    cout << "Enter connections in format <office1> <office2> <cost>:\n";
    for (int i = 0; i < E; i++) {
        cin >> edges[i].src >> edges[i].dest >> edges[i].cost;
    }

    kruskalMST(edges, V);
    return 0;
}
