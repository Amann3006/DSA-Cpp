#include <bits/stdc++.h>
using namespace std;

int main() {

    int n, m;
    cin >> n >> m;

    vector<vector<int>> dist(n, vector<int>(n, 1e9));

    // Distance to itself is 0
    for(int i = 0; i < n; i++) {
        dist[i][i] = 0;
    }

    // Input edges
    for(int i = 0; i < m; i++) {
        int u, v, wt;
        cin >> u >> v >> wt;

        dist[u][v] = wt;
    }

    // Floyd Warshall Algorithm
    for(int k = 0; k < n; k++) {

        for(int i = 0; i < n; i++) {

            for(int j = 0; j < n; j++) {

                if(dist[i][k] != 1e9 && dist[k][j] != 1e9) {

                    dist[i][j] = min(dist[i][j],
                                     dist[i][k] + dist[k][j]);
                }
            }
        }
    }

    // Print shortest distance matrix
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {

            if(dist[i][j] == 1e9) {
                cout << "INF ";
            }
            else {
                cout << dist[i][j] << " ";
            }
        }
        cout << endl;
    }

    return 0;
}