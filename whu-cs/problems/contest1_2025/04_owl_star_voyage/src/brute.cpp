#include <cstdlib>
#include <iostream>
#include <limits>
#include <utility>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;
    vector<long long> g(n + 1);
    for (int i = 1; i <= n; ++i) cin >> g[i];

    int m;
    cin >> m;
    vector<vector<pair<int, long long>>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int u, v;
        long long w;
        cin >> u >> v >> w;
        long long cost = w + llabs(g[u] - g[v]);
        adj[u].push_back({v, cost});
        adj[v].push_back({u, cost});
    }

    int s, e;
    cin >> s >> e;

    // O(n^2) unoptimized Dijkstra (passes Subtask 1 & 2, TLEs on Subtask 3).
    const long long INF = numeric_limits<long long>::max() / 4;
    vector<long long> dist(n + 1, INF);
    vector<char> vis(n + 1, 0);
    dist[s] = 0;

    for (int iter = 0; iter < n; ++iter) {
        int u = -1;
        for (int i = 1; i <= n; ++i) {
            if (!vis[i] && (u == -1 || dist[i] < dist[u])) u = i;
        }
        if (u == -1 || dist[u] >= INF) break;
        vis[u] = 1;
        for (auto [v, c] : adj[u]) {
            if (dist[u] + c < dist[v]) dist[v] = dist[u] + c;
        }
    }

    if (dist[e] >= INF) {
        cout << -1 << '\n';
    } else {
        cout << dist[e] << '\n';
    }
    return 0;
}
