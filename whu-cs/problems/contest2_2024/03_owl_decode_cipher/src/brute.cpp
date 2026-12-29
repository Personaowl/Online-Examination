#include <iostream>
#include <string>

using namespace std;

const long long MOD = 1000000007LL;
string s;

long long dfs(size_t pos) {
    if (pos == s.size()) return 1;
    long long res = dfs(pos + 1);
    if (pos + 1 < s.size()) {
        int two = (s[pos] - '0') * 10 + (s[pos + 1] - '0');
        if (two >= 10 && two <= 25) {
            res = (res + dfs(pos + 2)) % MOD;
        }
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!(cin >> s)) return 0;
    cout << dfs(0) << '\n';
    return 0;
}
