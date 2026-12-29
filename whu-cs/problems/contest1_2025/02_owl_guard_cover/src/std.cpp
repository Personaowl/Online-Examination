#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<string> g(n);
    for (int i = 0; i < n; ++i) cin >> g[i];

    // Transpose if m > n so frontier width m <= min(n, m) <= 10.
    if (m > n) {
        vector<string> t(m, string(n, '.'));
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < m; ++j)
                t[j][i] = g[i][j];
        g.swap(t);
        swap(n, m);
    }

    vector<int> p3(m + 1, 1);
    for (int i = 1; i <= m; ++i) p3[i] = p3[i - 1] * 3;
    const int S = p3[m];
    const int INF = 1e9;

    // Frontier digit meaning for each column j in [0..m-1]:
    // 0: covered (or wall), no guard here
    // 1: guard placed here
    // 2: empty cell not yet covered
    vector<int> dp(S, INF), ndp(S, INF);
    dp[0] = 0;

    for (int r = 0; r < n; ++r) {
        for (int c = 0; c < m; ++c) {
            fill(ndp.begin(), ndp.end(), INF);
            bool is_empty = (g[r][c] == '.');
            int pc = p3[c];
            int pl = (c > 0) ? p3[c - 1] : 0;

            for (int mask = 0; mask < S; ++mask) {
                int cur = dp[mask];
                if (cur >= INF) continue;

                int up = (mask / pc) % 3;
                int left = (c > 0) ? ((mask / pl) % 3) : 0;
                int base = mask - up * pc;

                // Option 1: Do not place a guard at (r, c)
                if (up != 2) {
                    int nstate = 0;
                    if (is_empty) {
                        nstate = (up == 1 || left == 1) ? 0 : 2;
                    }
                    int nmask = base + nstate * pc;
                    if (cur < ndp[nmask]) ndp[nmask] = cur;
                }

                // Option 2: Place a guard at (r, c)
                if (is_empty) {
                    int nmask = base + 1 * pc;
                    if (c > 0 && left == 2) {
                        nmask -= 2 * pl; // left cell becomes covered (2 -> 0)
                    }
                    if (cur + 1 < ndp[nmask]) ndp[nmask] = cur + 1;
                }
            }
            dp.swap(ndp);
        }
    }

    int ans = INF;
    for (int mask = 0; mask < S; ++mask) {
        if (dp[mask] >= ans) continue;
        bool ok = true;
        int tmp = mask;
        for (int j = 0; j < m; ++j) {
            if (tmp % 3 == 2) {
                ok = false;
                break;
            }
            tmp /= 3;
        }
        if (ok) ans = min(ans, dp[mask]);
    }
    cout << ans << '\n';
    return 0;
}
