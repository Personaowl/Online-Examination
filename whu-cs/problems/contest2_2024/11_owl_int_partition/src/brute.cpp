#include <iostream>

using namespace std;

const int MOD = 1000000007;

int dfs(int rem, int max_v) {
    if (rem == 0) return 1;
    int ans = 0;
    for (int v = (rem < max_v ? rem : max_v); v >= 1; --v) {
        ans += dfs(rem - v, v);
        if (ans >= MOD) ans -= MOD;
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    cout << dfs(n, n) << '\n';
    return 0;
}
