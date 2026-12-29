#include <algorithm>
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

    vector<int> sources(ks);
    for (int i = 0; i < ks; ++i) cin >> sources[i];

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

    // Run Dijkstra independently from each source: O(k_s * (n + m) log n).
    // Passes Subtask 1 & 2, TLEs on Subtask 3 when k_s is large.
    const long long INF = numeric_limits<long long>::max() / 4;
    long long best = INF;
    using P = pair<long long, int>;

    for (int s : sources) {
        vector<long long> dist(n + 1, INF);
        priority_queue<P, vector<P>, greater<P>> pq;
        dist[s] = 0;
        pq.push({0, s});
        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();
            if (d > dist[u] || d >= best) continue;
            if (is_target[u]) {
                best = min(best, d);
                break;
            }
            for (auto [v, w] : adj[u]) {
                if (d + w < dist[v]) {
                    dist[v] = d + w;
                    pq.push({dist[v], v});
                }
            }
        }
    }

    cout << (best >= INF ? -1 : best) << '\n';
    return 0;
}
