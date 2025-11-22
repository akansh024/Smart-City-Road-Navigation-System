#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <climits>
using namespace std;

class Road {
public:
    int roadId;
    string roadName;
    int length;
    int traffic;

    Road(int id, string name, int len, int traf) : roadId(id), roadName(name), length(len), traffic(traf) {}
};

class TreeNode {
public:
    int zoneId;
    string zoneName;
    TreeNode* left;
    TreeNode* right;
    vector<Road*> roads;

    TreeNode(int id, string name) : zoneId(id), zoneName(name), left(nullptr), right(nullptr) {}
};

class SmartCityNavigation {
private:
    vector<vector<pair<int, int>>> graph;
    TreeNode* zoneTree;
    vector<Road*> roads;
    int numNodes;

    // AVL Tree methods
    int height(TreeNode* node) {
        return node ? 1 + max(height(node->left), height(node->right)) : 0;
    }

    TreeNode* insertZone(TreeNode* node, int zoneId, string zoneName) {
        if (!node) return new TreeNode(zoneId, zoneName);

        if (zoneId < node->zoneId)
            node->left = insertZone(node->left, zoneId, zoneName);
        else
            node->right = insertZone(node->right, zoneId, zoneName);

        return node;
    }

    void inorderZones(TreeNode* node) {
        if (!node) return;
        inorderZones(node->left);
        cout << "Zone " << node->zoneId << ": " << node->zoneName << endl;
        inorderZones(node->right);
    }

    // Graph Algorithms
    void dijkstra(int start, int end) {
        vector<int> dist(numNodes, INT_MAX);
        vector<int> parent(numNodes, -1);
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

        dist[start] = 0;
        pq.push({0, start});

        while (!pq.empty()) {
            int u = pq.top().second;
            pq.pop();

            for (auto &edge : graph[u]) {
                int v = edge.first;
                int weight = edge.second;

                if (dist[v] > dist[u] + weight) {
                    dist[v] = dist[u] + weight;
                    parent[v] = u;
                    pq.push({dist[v], v});
                }
            }
        }

        cout << "Shortest path from " << start << " to " << end << ": " << dist[end] << " units\n";

        vector<int> path;
        for (int v = end; v != -1; v = parent[v])
            path.push_back(v);
        reverse(path.begin(), path.end());

        cout << "Path: ";
        for (int i = 0; i < path.size(); i++) {
            cout << path[i];
            if (i != path.size() - 1) cout << " -> ";
        }
        cout << endl;
    }

    // Kruskal's MST
    struct Edge {
        int u, v, weight;
        bool operator<(const Edge& other) const {
            return weight < other.weight;
        }
    };

    class UnionFind {
    private:
        vector<int> parent, rank;
    public:
        UnionFind(int n) {
            parent.resize(n);
            rank.resize(n, 0);
            for (int i = 0; i < n; i++) parent[i] = i;
        }

        int find(int x) {
            if (parent[x] != x) parent[x] = find(parent[x]);
            return parent[x];
        }

        void unite(int x, int y) {
            int rootX = find(x);
            int rootY = find(y);

            if (rank[rootX] < rank[rootY]) parent[rootX] = rootY;
            else if (rank[rootX] > rank[rootY]) parent[rootY] = rootX;
            else {
                parent[rootY] = rootX;
                rank[rootX]++;
            }
        }
    };

    void kruskalMST() {
        vector<Edge> edges;
        for (int u = 0; u < numNodes; u++) {
            for (auto &edge : graph[u]) {
                if (u < edge.first) edges.push_back({u, edge.first, edge.second});
            }
        }

        sort(edges.begin(), edges.end());
        UnionFind uf(numNodes);
        vector<Edge> mst;
        int totalWeight = 0;

        for (Edge edge : edges) {
            if (uf.find(edge.u) != uf.find(edge.v)) {
                uf.unite(edge.u, edge.v);
                mst.push_back(edge);
                totalWeight += edge.weight;
            }
        }

        cout << "Minimum Spanning Tree (Total cost: " << totalWeight << "):\n";
        for (Edge edge : mst) {
            cout << edge.u << " - " << edge.v << " : " << edge.weight << endl;
        }
    }

    // A* Search Algorithm
    int heuristic(int a, int b) {
        return abs(a - b); // Simple heuristic
    }

    void aStarSearch(int start, int end) {
        vector<int> gScore(numNodes, INT_MAX);
        vector<int> fScore(numNodes, INT_MAX);
        vector<int> cameFrom(numNodes, -1);
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> openSet;

        gScore[start] = 0;
        fScore[start] = heuristic(start, end);
        openSet.push({fScore[start], start});

        while (!openSet.empty()) {
            int current = openSet.top().second;
            openSet.pop();

            if (current == end) {
                cout << "A* Path found with cost: " << gScore[end] << endl;
                return;
            }

            for (auto &edge : graph[current]) {
                int neighbor = edge.first;1
                int tentative_gScore = gScore[current] + edge.second;

                if (tentative_gScore < gScore[neighbor]) {
                    cameFrom[neighbor] = current;
                    gScore[neighbor] = tentative_gScore;
                    fScore[neighbor] = gScore[neighbor] + heuristic(neighbor, end);
                    openSet.push({fScore[neighbor], neighbor});
                }
            }
        }
        cout << "No path found!\n";
    }

public:
    SmartCityNavigation(int nodes) : numNodes(nodes), zoneTree(nullptr) {
        graph.resize(nodes);
    }

    void addRoad(int from, int to, int weight) {
        graph[from].push_back({to, weight});
        graph[to].push_back({from, weight});
    }

    void addZone(int zoneId, string zoneName) {
        zoneTree = insertZone(zoneTree, zoneId, zoneName);
    }

    void findShortestPath(int start, int end) {
        dijkstra(start, end);
    }

    void planRoadNetwork() {
        kruskalMST();
    }

    void findOptimalPath(int start, int end) {
        aStarSearch(start, end);
    }

    void displayZones() {
        cout << "City Zones:\n";
        inorderZones(zoneTree);
    }

    void displayGraph() {
        cout << "Road Network:\n";
        for (int i = 0; i < numNodes; i++) {
            cout << "Node " << i << " connected to: ";
            for (auto &edge : graph[i]) {
                cout << edge.first << "(" << edge.second << ") ";
            }
            cout << endl;
        }
    }
};

int main() {
    SmartCityNavigation city(6);

    // Add roads
    city.addRoad(0, 1, 4);
    city.addRoad(0, 2, 2);
    city.addRoad(1, 2, 1);
    city.addRoad(1, 3, 5);
    city.addRoad(2, 3, 8);
    city.addRoad(2, 4, 10);
    city.addRoad(3, 4, 2);
    city.addRoad(3, 5, 6);
    city.addRoad(4, 5, 3);

    // Add zones
    city.addZone(1, "Downtown");
    city.addZone(2, "Residential");
    city.addZone(3, "Commercial");
    city.addZone(4, "Industrial");
    city.addZone(5, "Suburban");

    int choice;
    do {
        cout << "\nSmart City Navigation System\n";
        cout << "1. Display Zones\n";
        cout << "2. Display Road Network\n";
        cout << "3. Find Shortest Path (Dijkstra)\n";
        cout << "4. Plan Road Network (Kruskal MST)\n";
        cout << "5. Find Optimal Path (A* Search)\n";
        cout << "6. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        switch(choice) {
            case 1: city.displayZones(); break;
            case 2: city.displayGraph(); break;
            case 3: {
                int start, end;
                cout << "Enter start and end nodes: ";
                cin >> start >> end;
                city.findShortestPath(start, end);
                break;
            }
            case 4: city.planRoadNetwork(); break;
            case 5: {
                int start, end;
                cout << "Enter start and end nodes: ";
                cin >> start >> end;
                city.findOptimalPath(start, end);
                break;
            }
            case 6: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 6);

    return 0;
}