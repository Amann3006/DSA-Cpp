
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int findTheCity(int n, vector<vector<int>>& edges, int t) {
        vector<vector<int>> dist(n, vector<int>(n, INT_MAX));

        // Step 1: Initialize edges
        for (auto it : edges) {
            dist[it[0]][it[1]] = it[2];
            dist[it[1]][it[0]] = it[2];
        }

        // Step 2: Distance to itself is 0
        for (int i = 0; i < n; i++) {
            dist[i][i] = 0;
        }

        // Step 3: Floyd Warshall
        for (int k = 0; k < n; k++) {
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {

                    if (dist[i][k] == INT_MAX ||
                        dist[k][j] == INT_MAX) {
                        continue;
                    }

                    dist[i][j] = min(
                        dist[i][j],
                        dist[i][k] + dist[k][j]
                    );
                }
            }
        }

        // Step 4: Find city with minimum reachable cities
        int cntcity = n;
        int cityno = -1;

        for (int city = 0; city < n; city++) {
            int cnt = 0;

            for (int adj = 0; adj < n; adj++) {
                if (dist[city][adj] <= t) {
                    cnt++;
                }
            }

            if (cnt <= cntcity) {
                cntcity = cnt;
                cityno = city;
            }
        }

        return cityno;
    }
};

int main() {
    int n = 4;

    vector<vector<int>> edges = {
        {0, 1, 3},
        {1, 2, 1},
        {1, 3, 4},
        {2, 3, 1}
    };

    int threshold = 4;

    Solution obj;

    cout << obj.findTheCity(n, edges, threshold);

    return 0;
}
