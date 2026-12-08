#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
#include <tuple>
using namespace std;

// Structure to store an edge
struct Edge {
    int u, v, weight;
};

// Structure to store MST result
struct MSTResult {
    vector<Edge> edges;
    int totalCost = 0;
    bool valid = false;
};

// DSU class
class DSU {
private:
    vector<int> parent;
    vector<int> rank;

public:
    DSU(int n) {
        parent.resize(n);
        rank.resize(n, 0);

        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
    }

    // Finding operation
    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    // Union operation
    void unionSets(int x, int y) {
        int rootX = find(x);
        int rootY = find(y);

        if (rootX == rootY) {
            return;
        }
        if (rank[rootX] < rank[rootY]) {
            parent[rootX] = rootY;
        }
        else if (rank[rootX] > rank[rootY]) {
            parent[rootY] = rootX;
        }
        else {
            parent[rootY] = rootX;
            rank[rootX]++;
        }
    }
};

// Graph class
class Graph {
private:
    int V;

    // Adjacency list
    vector<vector<pair<int, int>>> adj;

    // Stores all edges for Kruskal
    vector<Edge> allEdges;

public:

    Graph(int vertices) {
        V = vertices;
        adj.resize(V);
    }

    // Add undirected weighted edge
    void addEdge(int u, int v, int weight) {

        adj[u].push_back({v, weight});
        adj[v].push_back({u, weight});

        allEdges.push_back({u, v, weight});
    }

    // Prim's Algorithm
    MSTResult primMST() {
        MSTResult result;
        vector<int> key(V, INT_MAX);
        vector<int> parent(V, -1);
        vector<bool> visited(V, false);

        // Starting vertex
        key[0] = 0;

        for (int count = 0; count < V; count++) {

            int u = -1;
            int minKey = INT_MAX;

            // Finding vertex with minimum key
            for (int i = 0; i < V; i++) {

                if (!visited[i] && key[i] < minKey) {
                    minKey = key[i];
                    u = i;
                }
            }
            // Graph is disconnected
            if (u == -1) {
                return result;
            }

            // Include vertex in MST
            visited[u] = true;

            // Store selected edge
            if (parent[u] != -1) {

                result.edges.push_back({
                    parent[u], u, key[u]
                });

                result.totalCost += key[u];
            }

            // Updating adjacent vertices
            for (int i = 0; i < adj[u].size(); i++) {

                int v = adj[u][i].first;
                int weight = adj[u][i].second;

                if (!visited[v] && weight < key[v]) {

                    key[v] = weight;
                    parent[v] = u;
                }
            }
        }

        result.valid = true;

        return result;
    }
    // Kruskal's Algorithm
    MSTResult kruskalMST() {
        MSTResult result;

        // Sort edges by weight
        vector<Edge> sortedEdges = allEdges;

        sort(sortedEdges.begin(), sortedEdges.end(),
             [](Edge a, Edge b) {
                 return a.weight < b.weight;
             });

        // Creating DSU
        DSU dsu(V);

        // Process edges in ascending order
        for (int i = 0; i < sortedEdges.size(); i++) {

            Edge current = sortedEdges[i];

            int rootU = dsu.find(current.u);
            int rootV = dsu.find(current.v);

            // If vertices belong to different components
            if (rootU != rootV) {

                // Accept edge
                result.edges.push_back(current);

                result.totalCost += current.weight;

                // Merge components
                dsu.unionSets(rootU, rootV);
            }

            // Stop when MST has V-1 edges
            if (result.edges.size() == V - 1) {
                break;
            }
        }

        if (result.edges.size() == V - 1) {
            result.valid = true;
        }

        return result;
    }

    // Display MST
    void displayMST(MSTResult result, string name) {

        cout << "\n========== " << name << " ==========\n";

        if (!result.valid) {
            cout << "MST does not exist. Graph is disconnected.\n";
            return;
        }

        cout << "Selected Edges:\n";

        for (int i = 0; i < result.edges.size(); i++) {

            cout << result.edges[i].u
                 << " - "
                 << result.edges[i].v
                 << " : "
                 << result.edges[i].weight
                 << endl;
        }

        cout << "Total MST Cost: "
             << result.totalCost << endl;
    }

    // Compare both MST results
    void compareMST(MSTResult prim, MSTResult kruskal) {

        cout << "\n========== MST COMPARISON ==========\n";

        if (!prim.valid || !kruskal.valid) {
            cout << "Cannot compare: MST does not exist.\n";
            return;
        }

        // Compare total costs
        if (prim.totalCost == kruskal.totalCost) {
            cout << "MST costs are the same.\n";
        }
        else {
            cout << "MST costs are different.\n";
        }

        // Store normalized edges
        vector<tuple<int, int, int>> primEdges;
        vector<tuple<int, int, int>> kruskalEdges;

        for (int i = 0; i < prim.edges.size(); i++) {

            int u = min(prim.edges[i].u, prim.edges[i].v);
            int v = max(prim.edges[i].u, prim.edges[i].v);

            primEdges.push_back({
                u, v, prim.edges[i].weight
            });
        }

        for (int i = 0; i < kruskal.edges.size(); i++) {

            int u = min(kruskal.edges[i].u, kruskal.edges[i].v);
            int v = max(kruskal.edges[i].u, kruskal.edges[i].v);

            kruskalEdges.push_back({
                u, v, kruskal.edges[i].weight
            });
        }

        sort(primEdges.begin(), primEdges.end());
        sort(kruskalEdges.begin(), kruskalEdges.end());

        // Compare edge sets
        if (primEdges == kruskalEdges) {
            cout << "Both MSTs contain identical edges.\n";
        }
        else {
            cout << "Both MSTs contain different edges.\n";
        }
    }
};

// Main function
int main() {

    int V, E;

    cout << "Enter number of vertices: ";
    cin >> V;

    cout << "Enter number of edges: ";
    cin >> E;

    if (V <= 0 || E < 0) {
        cout << "Invalid graph size!\n";
        return 1;
    }

    Graph g(V);

    cout << "\nEnter edges (u v weight):\n";

    for (int i = 0; i < E; i++) {

        int u, v, weight;

        cin >> u >> v >> weight;

        if (u < 0 || u >= V || v < 0 || v >= V) {
            cout << "Invalid vertex number!\n";
            return 1;
        }

        g.addEdge(u, v, weight);
    }

    // Run Prim's Algorithm
    MSTResult primResult = g.primMST();

    // Run Kruskal's Algorithm
    MSTResult kruskalResult = g.kruskalMST();

    // Display results
    g.displayMST(primResult, "PRIM'S ALGORITHM");

    g.displayMST(kruskalResult, "KRUSKAL'S ALGORITHM");
    // Compare both results
    g.compareMST(primResult, kruskalResult);

    return 0;
}