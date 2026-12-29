#include <cmath>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <queue>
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

    const long long INF = numeric_limits<long long>::max() / 4;
    vector<long long> dist(n + 1, INF);
    using P = pair<long long, int>;
    priority_queue<P, vector<P>, greater<P>> pq;
    dist[s] = 0;
    pq.push({0, s});

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d > dist[u]) continue;
        if (u == e) break;
        for (auto [v, c] : adj[u]) {
            if (d + c < dist[v]) {
                dist[v] = d + c;
                pq.push({dist[v], v});
            }
        }
    }

    if (dist[e] >= INF) {
        cout << -1 << '\n';
    } else {
        cout << dist[e] << '\n';
    }
    return 0;
}
