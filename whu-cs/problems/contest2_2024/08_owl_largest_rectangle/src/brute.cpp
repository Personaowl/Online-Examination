#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;
    vector<long long> h(n);
    for (int i = 0; i < n; ++i) cin >> h[i];

    long long ans = 0;
    for (int i = 0; i < n; ++i) {
        long long mn = h[i];
        for (int j = i; j < n; ++j) {
            mn = min(mn, h[j]);
            ans = max(ans, mn * (j - i + 1));
        }
    }
    cout << ans << '\n';
    return 0;
}
