#include <algorithm>
#include <iostream>
#include <limits>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    int sz = 1;
    while (sz < n) sz <<= 1;
    const int NEG_INF = numeric_limits<int>::min();
    vector<int> seg(2 * sz, NEG_INF);

    for (int i = 0; i < n; ++i) cin >> seg[sz + i];
    for (int i = sz - 1; i >= 1; --i) {
        seg[i] = max(seg[i << 1], seg[i << 1 | 1]);
    }

    for (int i = 0; i < m; ++i) {
        int op, x, y;
        cin >> op >> x >> y;
        if (op == 1) {
            int pos = sz + (x - 1);
            seg[pos] = y;
            for (pos >>= 1; pos >= 1; pos >>= 1) {
                seg[pos] = max(seg[pos << 1], seg[pos << 1 | 1]);
            }
        } else {
            int l = sz + (x - 1);
            int r = sz + (y - 1);
            int ans = NEG_INF;
            while (l <= r) {
                if (l & 1) ans = max(ans, seg[l++]);
                if (!(r & 1)) ans = max(ans, seg[r--]);
                l >>= 1;
                r >>= 1;
            }
            cout << ans << '\n';
        }
    }
    return 0;
}
