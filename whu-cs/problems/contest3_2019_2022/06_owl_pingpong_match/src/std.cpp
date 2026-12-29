#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<int> forbid(n, 0);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        forbid[u - 1] |= (1 << (v - 1));
    }

    int N = 1 << n;
    vector<long long> dp(N, 0);
    dp[N - 1] = 1;
    for (int mask = N - 2; mask >= 0; mask--) {
        int i = __builtin_popcount((unsigned)mask);
        int avail = ((N - 1) ^ mask) & (~forbid[i]);
        long long ways = 0;
        while (avail) {
            int lsb = avail & -avail;
            ways += dp[mask | lsb];
            avail ^= lsb;
        }
        dp[mask] = ways;
    }

    cout << dp[0] << '\n';
    if (dp[0] == 0) {
        cout << -1 << '\n';
        return 0;
    }
    int mask = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if ((mask & (1 << j)) == 0 && (forbid[i] & (1 << j)) == 0) {
                if (dp[mask | (1 << j)] > 0) {
                    if (i) cout << ' ';
                    cout << (j + 1);
                    mask |= (1 << j);
                    break;
                }
            }
        }
    }
    cout << '\n';
    return 0;
}
