#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;
    vector<long long> t(n);
    for (int i = 0; i < n; ++i) cin >> t[i];
    sort(t.begin(), t.end());

    long long ans = 0;
    int r = n - 1;
    while (r >= 3) {
        long long c1 = 2 * t[0] + t[r - 1] + t[r];
        long long c2 = t[0] + 2 * t[1] + t[r];
        ans += min(c1, c2);
        r -= 2;
    }
    if (r == 2) ans += t[0] + t[1] + t[2];
    else if (r == 1) ans += t[1];
    else if (r == 0) ans += t[0];

    cout << ans << '\n';
    return 0;
}
