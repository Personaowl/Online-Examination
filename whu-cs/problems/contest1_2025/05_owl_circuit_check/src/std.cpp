#include <algorithm>
#include <iostream>
#include <numeric>
#include <utility>
#include <vector>

using namespace std;

struct DSU {
    vector<int> p, sz;
    explicit DSU(int n) : p(n), sz(n, 1) { iota(p.begin(), p.end(), 0); }
    int find(int x) {
        while (p[x] != x) {
            p[x] = p[p[x]];
            x = p[x];
        }
        return x;
    }
    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return;
        if (sz[a] < sz[b]) swap(a, b);
        p[b] = a;
        sz[a] += sz[b];
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int k;
        cin >> k;
        vector<pair<int, int>> eq, neq;
        vector<int> vals;
        vals.reserve(2 * k);

        for (int i = 0; i < k; ++i) {
            int x, y, op;
            cin >> x >> y >> op;
            vals.push_back(x);
            vals.push_back(y);
            if (op == 1) {
                eq.push_back({x, y});
            } else {
                neq.push_back({x, y});
            }
        }

        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());
        auto get_id = [&](int v) -> int {
            return static_cast<int>(lower_bound(vals.begin(), vals.end(), v) - vals.begin());
        };

        DSU dsu(static_cast<int>(vals.size()));
        for (auto [x, y] : eq) {
            dsu.unite(get_id(x), get_id(y));
        }

        bool ok = true;
        for (auto [x, y] : neq) {
            if (dsu.find(get_id(x)) == dsu.find(get_id(y))) {
                ok = false;
                break;
            }
        }
        cout << (ok ? "YES\n" : "NO\n");
    }
    return 0;
}
