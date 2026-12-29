#include <algorithm>
#include <iomanip>
#include <iostream>
#include <limits>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<long long> a(n), b(m);
    for (int i = 0; i < n; ++i) cin >> a[i];
    for (int i = 0; i < m; ++i) cin >> b[i];

    if (n > m) {
        swap(a, b);
        swap(n, m);
    }

    // Classic O(log(min(n, m))) partition binary search
    const long long NEG_INF = numeric_limits<long long>::min() / 4;
    const long long POS_INF = numeric_limits<long long>::max() / 4;
    int half = (n + m + 1) / 2;
    int lo = 0, hi = n;
    double ans = 0.0;
    while (lo <= hi) {
        int i = (lo + hi) / 2;
        int j = half - i;
        long long a_left = (i == 0) ? NEG_INF : a[i - 1];
        long long a_right = (i == n) ? POS_INF : a[i];
        long long b_left = (j == 0) ? NEG_INF : b[j - 1];
        long long b_right = (j == m) ? POS_INF : b[j];

        if (a_left <= b_right && b_left <= a_right) {
            if ((n + m) % 2 == 1) {
                ans = static_cast<double>(max(a_left, b_left));
            } else {
                ans = (static_cast<double>(max(a_left, b_left)) + static_cast<double>(min(a_right, b_right))) / 2.0;
            }
            break;
        } else if (a_left > b_right) {
            hi = i - 1;
        } else {
            lo = i + 1;
        }
    }

    cout << fixed << setprecision(1) << ans << '\n';
    return 0;
}
