#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Graph {
    int n; // number of cities
    vector<string> city; // city names
    vector<vector<int>> adj; // adjacency matrix

public:
    // Constructor
    Graph(int num) {
        n = num;
        adj.resize(n, vector<int>(n, 0));
        city.resize(n);
    }

    // Function to input city names
    void inputCities() {
        cout << "Enter names of " << n << " cities:\n";
        for (int i = 0; i < n; i++) {
            cout << "City " << i + 1 << ": ";
            cin >> city[i];
        }
    }

    // Function to add flight path
    void addFlight(int u, int v, int cost) {
        adj[u][v] = cost;
        adj[v][u] = cost; // assuming undirected (bi-directional flight)
    }

    // Function to input edges
    void inputFlights() {
        int edges;
        cout << "Enter number of flight paths: ";
        cin >> edges;

        cout << "Enter flight paths in format: <city1_index> <city2_index> <cost>\n";
        cout << "(Example: 1 2 500 means flight between City1 & City2 with cost 500)\n";
        for (int i = 0; i < edges; i++) {
            int u, v, cost;
            cin >> u >> v >> cost;
            addFlight(u - 1, v - 1, cost);
        }
    }

    // Display adjacency matrix
    void displayMatrix() {
        cout << "\nAdjacency Matrix (Flight Cost):\n";
        cout << "      ";
        for (int i = 0; i < n; i++)
            cout << city[i] << "\t";
        cout << endl;

        for (int i = 0; i < n; i++) {
            cout << city[i] << "\t";
            for (int j = 0; j < n; j++)
                cout << adj[i][j] << "\t";
            cout << endl;
        }
    }

    // DFS to check connectivity
    void DFS(int v, vector<bool> &visited) {
        visited[v] = true;
        for (int i = 0; i < n; i++) {
            if (adj[v][i] != 0 && !visited[i])
                DFS(i, visited);
        }
    }

    // Function to check if graph is connected
    void isConnected() {
        vector<bool> visited(n, false);
        DFS(0, visited); // Start DFS from first city

        for (bool v : visited) {
            if (!v) {
                cout << "\nGraph is NOT Connected.\n";
                return;
            }
        }
        cout << "\nGraph is Connected.\n";
    }
};

// Main function
int main() {
    int n;
    cout << "Enter number of cities: ";
    cin >> n;

    Graph g(n);
    g.inputCities();
    g.inputFlights();
    g.displayMatrix();
    g.isConnected();

    return 0;
}
