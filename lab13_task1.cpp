#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <set>
using namespace std;

struct Edge {
    int u, v, w;
};

typedef pair<int, int> pii;  // (neighbor, weight)

struct DSU {
    vector<int> parent, rnk;
    DSU(int n) : parent(n), rnk(n, 0) {
        for (int i = 0; i < n; i++) parent[i] = i;
    }
    int find(int x) {
        if (parent[x] != x) parent[x] = find(parent[x]);
        return parent[x];
    }
    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (rnk[a] < rnk[b]) swap(a, b);
        parent[b] = a;
        if (rnk[a] == rnk[b]) rnk[a]++;
        return true;
    }
};

//Prim's Algorithm 
vector<Edge> prim(const vector<vector<pii>>& adj, int N, int& totalCost) {
    vector<Edge> mst;
    vector<bool> inMST(N, false);
    // min-heap of (weight, vertex, parent)
    priority_queue<Edge, vector<Edge>, bool (*)(const Edge&, const Edge&)> pq(
        [](const Edge& a, const Edge& b) { return a.w > b.w; });

    totalCost = 0;
    inMST[0] = true;
    for (auto& p : adj[0]) pq.push({0, p.first, p.second});

    while (!pq.empty() && (int)mst.size() < N - 1) {
        Edge e = pq.top();
        pq.pop();
        if (inMST[e.v]) continue; 
        inMST[e.v] = true;
        mst.push_back(e);
        totalCost += e.w;
        for (auto& p : adj[e.v])
            if (!inMST[p.first]) pq.push({e.v, p.first, p.second});
    }
    return mst;
}

//  Kruskal's Algorithm 
vector<Edge> kruskal(const vector<vector<pii>>& adj, int N, int& totalCost) {
    // Collect every edge once (u < v) from the adjacency list
    vector<Edge> edges;
    for (int u = 0; u < N; u++)
        for (auto& p : adj[u])
            if (u < p.first) edges.push_back({u, p.first, p.second});

    sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b) {
        if (a.w != b.w) return a.w < b.w;
        if (a.u != b.u) return a.u < b.u;
        return a.v < b.v;
    });

    DSU dsu(N);
    vector<Edge> mst;
    totalCost = 0;
    for (auto& e : edges) {
        if (dsu.unite(e.u, e.v)) {
            mst.push_back(e);
            totalCost += e.w;
            if ((int)mst.size() == N - 1) break;
        }
    }
    return mst;
}

// Normalising an edge so (u,v) and (v,u) compare equal
static pair<int, int> norm(const Edge& e) {
    return {min(e.u, e.v), max(e.u, e.v)};
}

void printEdges(const vector<Edge>& mst) {
    for (auto& e : mst)
        cout << "  " << e.u << " -- " << e.v << "  (weight " << e.w << ")\n";
}

int main() {
    int N, E;
    cout << "Enter number of vertices and edges: ";
    cin >> N >> E;

    vector<vector<pii>> adj(N);
    cout << "Enter each edge as: u v weight (vertices 0.." << N - 1 << ")\n";
    for (int i = 0; i < E; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});  
    }

    // making an adjacency list
    cout << "\nAdjacency List:\n";
    for (int u = 0; u < N; u++) {
        cout << "  " << u << ":";
        for (auto& p : adj[u]) cout << " (" << p.first << ", w=" << p.second << ")";
        cout << "\n";
    }

    int primCost, kruskalCost;
    vector<Edge> primMST = prim(adj, N, primCost);
    vector<Edge> kruskalMST = kruskal(adj, N, kruskalCost);

    cout << "\nPrim's MST (start vertex 0)\n";
    printEdges(primMST);
    cout << "Total cost: " << primCost << "\n";

    cout << "\nKruskal's MST (in order chosen)\n";
    printEdges(kruskalMST);
    cout << "Total cost: " << kruskalCost << "\n";

    set<pair<int, int>> ps, ks;
    for (auto& e : primMST) ps.insert(norm(e));
    for (auto& e : kruskalMST) ks.insert(norm(e));

    cout << "\nComparison\n";
    cout << "MST cost same in both algorithms? "
         << (primCost == kruskalCost ? "YES" : "NO") << "\n";
    cout << "Edge sets identical? " << (ps == ks ? "YES" : "NO") << "\n";
    if (ps != ks && primCost == kruskalCost)
        cout << "(Edge sets differ because of equal-weight edges, but the "
                "total cost is the same - both trees are valid MSTs.)\n";

    return 0;
}