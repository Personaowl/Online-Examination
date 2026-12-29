#include <iostream>
#include <string>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    if (!(cin >> s)) return 0;
    const long long MOD = 1000000007LL;
    long long dp0 = 1, dp1 = 1;
    for (size_t i = 1; i < s.size(); ++i) {
        long long cur = dp1;
        int two = (s[i - 1] - '0') * 10 + (s[i] - '0');
        if (two >= 10 && two <= 25) {
            cur = (cur + dp0) % MOD;
        }
        dp0 = dp1;
        dp1 = cur;
    }
    cout << dp1 << '\n';
    return 0;
}
