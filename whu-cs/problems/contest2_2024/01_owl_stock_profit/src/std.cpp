#include <algorithm>
#include <iostream>
#include <limits>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    long long mn = numeric_limits<long long>::max();
    long long ans = 0;
    for (int i = 0; i < n; ++i) {
        long long x;
        cin >> x;
        if (i > 0) ans = max(ans, x - mn);
        mn = min(mn, x);
    }
    cout << ans << '\n';
    return 0;
}
