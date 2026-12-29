#include <algorithm>
#include <array>
#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    vector<long long> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    sort(a.begin(), a.end());

    vector<array<long long, 3>> res;
    for (int i = 0; i < n; ++i) {
        if (i > 0 && a[i] == a[i - 1]) continue;
        if (a[i] > 0) break;
        int l = i + 1, r = n - 1;
        while (l < r) {
            long long s = a[i] + a[l] + a[r];
            if (s == 0) {
                res.push_back({a[i], a[l], a[r]});
                long long lv = a[l], rv = a[r];
                while (l < r && a[l] == lv) ++l;
                while (l < r && a[r] == rv) --r;
            } else if (s < 0) {
                ++l;
            } else {
                --r;
            }
        }
    }

    cout << res.size() << '\n';
    for (const auto& t : res) {
        cout << t[0] << ' ' << t[1] << ' ' << t[2] << '\n';
    }
    return 0;
}
