#include <bits/stdc++.h>
using namespace std;

vector<int> bellmanFord(int V, vector<vector<int>>& edges, int src) {

    vector<int> dis(V, 1e8);
    dis[src] = 0;

    // Step 1: Relax all edges V-1 times
    for(int i = 0; i < V-1; i++) {

        for(auto it : edges) {

            int u = it[0];
            int v = it[1];
            int wt = it[2];

            if(dis[u] != 1e8 && dis[u] + wt < dis[v]) {
                dis[v] = dis[u] + wt;
            }
        }
    }

    // Step 2: Check negative weight cycle
    for(auto it : edges) {

        int u = it[0];
        int v = it[1];
        int wt = it[2];

        if(dis[u] != 1e8 && dis[u] + wt < dis[v]) {
            return {-1};
        }
    }

    return dis;
}

int main() {

    int V, E;
    cin >> V >> E;

    vector<vector<int>> edges;

    // Input edges: u, v, weight
    for(int i = 0; i < E; i++) {

        int u, v, wt;
        cin >> u >> v >> wt;

        edges.push_back({u, v, wt});
    }

    int src;
    cin >> src;

    vector<int> ans = bellmanFord(V, edges, src);

    if(ans.size() == 1 && ans[0] == -1) {
        cout << "Negative weight cycle detected";
    }
    else {
        for(int i = 0; i < V; i++) {
            if(ans[i] == 1e8) {
                cout << "INF ";
            }
            else {
                cout << ans[i] << " ";
            }
        }
    }

    return 0;
}