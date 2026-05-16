#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <climits>
using namespace std;

// ---------------- Selection Sort ----------------
void selectionSort(vector<int>& A) {
    vector<int> U = A;

    for (int i = 0; i < A.size(); i++) {
        int min_idx = i;

        for (int j = i + 1; j < A.size(); j++) {
            if (A[j] < A[min_idx]) {
                min_idx = j;
            }
        }

        swap(A[i], A[min_idx]);
    }

    cout << "Selection Sort:\nUnsorted array: ";
    for (int x : U) cout << x << " ";

    cout << "\nSorted array: ";
    for (int x : A) cout << x << " ";
    cout << "\n\n";
}

// ---------------- Job Scheduling ----------------
struct Job {
    char id;
    int deadline;
    int profit;
};

bool compare(Job a, Job b) {
    return a.profit > b.profit;
}

void jobScheduling(vector<Job>& jobs) {
    sort(jobs.begin(), jobs.end(), compare);

    int maxDeadline = 0;
    for (auto job : jobs)
        maxDeadline = max(maxDeadline, job.deadline);

    vector<char> result(maxDeadline + 1, '\0');
    int totalProfit = 0;

    for (auto job : jobs) {
        for (int j = job.deadline; j > 0; j--) {
            if (result[j] == '\0') {
                result[j] = job.id;
                totalProfit += job.profit;
                break;
            }
        }
    }

    cout << "Job Scheduling Problem:\nJobs sequence: ";
    for (int i = 1; i <= maxDeadline; i++) {
        if (result[i] != '\0')
            cout << result[i] << " ";
    }

    cout << "\nTotal Profit: " << totalProfit << "\n\n";
}

// ---------------- Prim's MST ----------------
class PrimGraph {
    int V;
    vector<vector<int>> graph;

public:
    PrimGraph(int v, vector<vector<int>> g) {
        V = v;
        graph = g;
    }

    int minKey(vector<int>& key, vector<bool>& mstSet) {
        int min = INT_MAX, min_index;

        for (int v = 0; v < V; v++) {
            if (!mstSet[v] && key[v] < min) {
                min = key[v];
                min_index = v;
            }
        }

        return min_index;
    }

    void primMST() {
        vector<int> parent(V);
        vector<int> key(V, INT_MAX);
        vector<bool> mstSet(V, false);

        key[0] = 0;
        parent[0] = -1;

        for (int count = 0; count < V - 1; count++) {
            int u = minKey(key, mstSet);
            mstSet[u] = true;

            for (int v = 0; v < V; v++) {
                if (graph[u][v] && !mstSet[v] && graph[u][v] < key[v]) {
                    parent[v] = u;
                    key[v] = graph[u][v];
                }
            }
        }

        int minimumCost = 0;
        cout << "Prim's Minimum Spanning Tree:\n";

        for (int i = 1; i < V; i++) {
            cout << parent[i] << " -- " << i << " == " << graph[i][parent[i]] << "\n";
            minimumCost += graph[i][parent[i]];
        }

        cout << "Minimum Cost = " << minimumCost << "\n\n";
    }
};

// ---------------- Kruskal's MST ----------------
struct Edge {
    int u, v, weight;
};

bool edgeCompare(Edge a, Edge b) {
    return a.weight < b.weight;
}

class KruskalGraph {
    int V;
    vector<Edge> edges;

public:
    KruskalGraph(int v) {
        V = v;
    }

    void addEdge(int u, int v, int w) {
        edges.push_back({u, v, w});
    }

    int findParent(vector<int>& parent, int i) {
        if (parent[i] == i)
            return i;
        return findParent(parent, parent[i]);
    }

    void unionSet(vector<int>& parent, vector<int>& rank, int x, int y) {
        int xroot = findParent(parent, x);
        int yroot = findParent(parent, y);

        if (rank[xroot] < rank[yroot])
            parent[xroot] = yroot;
        else if (rank[xroot] > rank[yroot])
            parent[yroot] = xroot;
        else {
            parent[yroot] = xroot;
            rank[xroot]++;
        }
    }

    void kruskalMST() {
        vector<Edge> result;

        sort(edges.begin(), edges.end(), edgeCompare);

        vector<int> parent(V);
        vector<int> rank(V, 0);

        for (int i = 0; i < V; i++)
            parent[i] = i;

        int e = 0, i = 0;

        while (e < V - 1 && i < edges.size()) {
            Edge next = edges[i++];

            int x = findParent(parent, next.u);
            int y = findParent(parent, next.v);

            if (x != y) {
                result.push_back(next);
                unionSet(parent, rank, x, y);
                e++;
            }
        }

        int minimumCost = 0;
        cout << "Kruskal's Minimum Spanning Tree:\n";

        for (auto edge : result) {
            cout << edge.u << " -- " << edge.v << " == " << edge.weight << "\n";
            minimumCost += edge.weight;
        }

        cout << "Minimum Cost = " << minimumCost << "\n\n";
    }
};

// ---------------- Dijkstra Algorithm ----------------
void dijkstra(vector<vector<int>>& graph, int src) {
    int V = graph.size();

    vector<int> dist(V, INT_MAX);
    vector<bool> visited(V, false);

    dist[src] = 0;

    for (int count = 0; count < V - 1; count++) {
        int u = -1;

        for (int i = 0; i < V; i++) {
            if (!visited[i] && (u == -1 || dist[i] < dist[u]))
                u = i;
        }

        visited[u] = true;

        for (int v = 0; v < V; v++) {
            if (graph[u][v] && !visited[v] &&
                dist[u] != INT_MAX &&
                dist[u] + graph[u][v] < dist[v]) {

                dist[v] = dist[u] + graph[u][v];
            }
        }
    }

    cout << "Dijkstra Shortest Path from Source " << src << ":\n";
    for (int i = 0; i < V; i++) {
        cout << "To " << i << " -> " << dist[i] << "\n";
    }
}

// ---------------- Main Function ----------------
int main() {

    // Selection Sort
    int n;
    cout << "Enter number of elements: ";
    cin >> n;

    vector<int> arr(n);

    for (int i = 0; i < n; i++) {
        cout << "Enter element " << i + 1 << ": ";
        cin >> arr[i];
    }

    selectionSort(arr);

    // Job Scheduling
    int jobsCount;
    cout << "Enter number of jobs: ";
    cin >> jobsCount;

    vector<Job> jobs(jobsCount);

    for (int i = 0; i < jobsCount; i++) {
        cout << "Enter job id, deadline and profit: ";
        cin >> jobs[i].id >> jobs[i].deadline >> jobs[i].profit;
    }

    jobScheduling(jobs);

    // Graph Input
    int V;
    cout << "Enter number of vertices: ";
    cin >> V;

    vector<vector<int>> graph(V, vector<int>(V));

    cout << "Enter adjacency matrix:\n";
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            cin >> graph[i][j];
        }
    }

    // Prim's MST
    PrimGraph pg(V, graph);
    pg.primMST();

    // Kruskal's MST
    KruskalGraph kg(V);

    for (int i = 0; i < V; i++) {
        for (int j = i + 1; j < V; j++) {
            if (graph[i][j] != 0)
                kg.addEdge(i, j, graph[i][j]);
        }
    }

    kg.kruskalMST();

    // Dijkstra
    dijkstra(graph, 0);

    return 0;
}

/*

Enter number of elements:
5

Enter element 1:
2
Enter element 2:
5
Enter element 3:
1
Enter element 4:
0
Enter element 5:
10

Enter number of jobs:
3

Enter job id, deadline and profit:
a 2 100

Enter job id, deadline and profit:
b 1 50

Enter job id, deadline and profit:
c 3 150

Enter number of vertices:
5

Enter adjacency matrix:
0 4 0 0 0
4 0 5 0 3
0 5 0 1 6
0 0 1 0 0
0 3 6 0 0


*/