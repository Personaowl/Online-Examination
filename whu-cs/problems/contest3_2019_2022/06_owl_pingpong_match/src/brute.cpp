#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<vector<bool>> bad(n, vector<bool>(n, false));
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        bad[u - 1][v - 1] = true;
    }
    vector<int> p(n), first_p;
    iota(p.begin(), p.end(), 0);
    long long cnt = 0;
    do {
        bool ok = true;
        for (int i = 0; i < n; i++) {
            if (bad[i][p[i]]) { ok = false; break; }
        }
        if (ok) {
            if (cnt == 0) first_p = p;
            cnt++;
        }
    } while (next_permutation(p.begin(), p.end()));

    cout << cnt << '\n';
    if (cnt == 0) {
        cout << -1 << '\n';
    } else {
        for (int i = 0; i < n; i++) {
            if (i) cout << ' ';
            cout << (first_p[i] + 1);
        }
        cout << '\n';
    }
    return 0;
}
