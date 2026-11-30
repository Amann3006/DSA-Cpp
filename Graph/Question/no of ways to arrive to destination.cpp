
#include <bits/stdc++.h>
using namespace std;

int countPaths(int n, vector<vector<int>>& roads) {
    const int MOD = 1e9 + 7;

    vector<vector<pair<int, int>>> adj(n);

    // Build adjacency list
    for (auto &road : roads) {
        int u = road[0];
        int v = road[1];
        int wt = road[2];

        adj[u].push_back({v, wt});
        adj[v].push_back({u, wt});
    }

    vector<long long> dist(n, LLONG_MAX);
    vector<long long> ways(n, 0);

    priority_queue<
        pair<long long, int>,
        vector<pair<long long, int>>,
        greater<pair<long long, int>>
    > pq;

    dist[0] = 0;
    ways[0] = 1;

    pq.push({0, 0});

    while (!pq.empty()) {
        long long d = pq.top().first;
        int node = pq.top().second;
        pq.pop();

        if (d > dist[node]) continue;

        for (auto it : adj[node]) {
            int adjNode = it.first;
            int wt = it.second;

            // Found a shorter path
            if (d + wt < dist[adjNode]) {
                dist[adjNode] = d + wt;
                ways[adjNode] = ways[node];

                pq.push({dist[adjNode], adjNode});
            }

            // Found another shortest path
            else if (d + wt == dist[adjNode]) {
                ways[adjNode] =
                    (ways[adjNode] + ways[node]) % MOD;
            }
        }
    }

    return ways[n - 1] % MOD;
}

int main() {
    int n, m;
    cin >> n >> m;

    vector<vector<int>> roads(m, vector<int>(3));

    for (int i = 0; i < m; i++) {
        cin >> roads[i][0]
            >> roads[i][1]
            >> roads[i][2];
    }

    cout << countPaths(n, roads) << endl;

    return 0;
}
