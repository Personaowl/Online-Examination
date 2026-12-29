#include <iostream>
#include <limits>
#include <tuple>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<tuple<int, int, long long, long long>> edges;
    edges.reserve(m);
    for (int i = 0; i < m; ++i) {
        int u, v;
        long long w, x;
        cin >> u >> v >> w >> x;
        edges.emplace_back(u, v, w, x);
    }

    const long long INF = numeric_limits<long long>::max() / 4;
    vector<long long> dist(n + 1, INF);
    dist[1] = 0;

    // O(n * m) Bellman-Ford style relaxation (passes Subtask 1 & 2, TLEs on Subtask 3).
    for (int iter = 0; iter < n; ++iter) {
        bool updated = false;
        for (const auto& [u, v, w, x] : edges) {
            if (dist[u] <= x && x + w < dist[v]) {
                dist[v] = x + w;
                updated = true;
            }
        }
        if (!updated) break;
    }

    if (dist[n] >= INF) {
        cout << -1 << '\n';
    } else {
        cout << dist[n] << '\n';
    }
    return 0;
}
