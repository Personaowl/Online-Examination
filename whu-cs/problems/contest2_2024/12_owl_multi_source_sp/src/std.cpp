#include <iostream>
#include <limits>
#include <queue>
#include <utility>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, ks, kt;
    if (!(cin >> n >> m >> ks >> kt)) return 0;

    const long long INF = numeric_limits<long long>::max() / 4;
    vector<long long> dist(n + 1, INF);
    using P = pair<long long, int>;
    priority_queue<P, vector<P>, greater<P>> pq;

    for (int i = 0; i < ks; ++i) {
        int s;
        cin >> s;
        dist[s] = 0;
        pq.push({0, s});
    }

    vector<char> is_target(n + 1, 0);
    for (int i = 0; i < kt; ++i) {
        int t;
        cin >> t;
        is_target[t] = 1;
    }

    vector<vector<pair<int, long long>>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int u, v;
        long long w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
    }

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d > dist[u]) continue;
        if (is_target[u]) {
            cout << d << '\n';
            return 0;
        }
        for (auto [v, w] : adj[u]) {
            if (d + w < dist[v]) {
                dist[v] = d + w;
                pq.push({dist[v], v});
            }
        }
    }

    cout << -1 << '\n';
    return 0;
}
