#include <iostream>
#include <queue>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int k;
        cin >> k;
        unordered_map<int, vector<int>> adj;
        vector<pair<int, int>> neq;
        for (int i = 0; i < k; ++i) {
            int x, y, op;
            cin >> x >> y >> op;
            if (op == 1) {
                adj[x].push_back(y);
                adj[y].push_back(x);
            } else {
                neq.push_back({x, y});
            }
        }

        // O(k^2) per-query BFS brute force (passes Subtask 1, TLEs on Subtask 2 & 3).
        bool ok = true;
        for (auto [s, t] : neq) {
            if (s == t) {
                ok = false;
                break;
            }
            unordered_set<int> vis;
            queue<int> q;
            vis.insert(s);
            q.push(s);
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                if (u == t) {
                    ok = false;
                    break;
                }
                auto it = adj.find(u);
                if (it == adj.end()) continue;
                for (int v : it->second) {
                    if (vis.insert(v).second) q.push(v);
                }
            }
            if (!ok) break;
        }
        cout << (ok ? "YES\n" : "NO\n");
    }
    return 0;
}
