#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {

        vector<int> dist(n + 1, 1e9);
        dist[k] = 0;

        // Bellman-Ford
        for(int i = 1; i < n; i++) {

            for(auto it : times) {

                int u = it[0];
                int v = it[1];
                int wt = it[2];

                if(dist[u] != 1e9 && dist[u] + wt < dist[v]) {
                    dist[v] = dist[u] + wt;
                }
            }
        }

        int ans = 0;

        for(int i = 1; i <= n; i++) {

            if(dist[i] == 1e9) {
                return -1;
            }

            ans = max(ans, dist[i]);
        }

        return ans;
    }
};

int main() {

    int n, m;
    cin >> n >> m;

    vector<vector<int>> times;

    for(int i = 0; i < m; i++) {
        int u, v, wt;
        cin >> u >> v >> wt;

        times.push_back({u, v, wt});
    }

    int k;
    cin >> k;

    Solution obj;

    cout << obj.networkDelayTime(times, n, k);

    return 0;
}