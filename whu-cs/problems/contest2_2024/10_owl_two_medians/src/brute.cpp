#include <iomanip>
#include <iostream>
#include <utility>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<long long> c;
    c.reserve(n + m);
    for (int i = 0; i < n + m; ++i) {
        long long x;
        cin >> x;
        c.push_back(x);
    }

    // O((n+m)^2) selection sort brute force (passes Subtask 1, TLEs on Subtask 2).
    int tot = n + m;
    for (int i = 0; i < tot; ++i) {
        int mn = i;
        for (int j = i + 1; j < tot; ++j) {
            if (c[j] < c[mn]) mn = j;
        }
        swap(c[i], c[mn]);
    }

    double ans = (tot % 2 == 1)
        ? static_cast<double>(c[tot / 2])
        : (static_cast<double>(c[tot / 2 - 1]) + static_cast<double>(c[tot / 2])) / 2.0;
    cout << fixed << setprecision(1) << ans << '\n';
    return 0;
}
