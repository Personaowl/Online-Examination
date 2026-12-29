#include <iostream>
#include <limits>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;
    vector<long long> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];

    long long best_sum = numeric_limits<long long>::min();
    int best_l = 1, best_r = 1;
    for (int l = 1; l <= n; ++l) {
        long long s = 0;
        for (int r = l; r <= n; ++r) {
            s += a[r];
            if (s > best_sum) {
                best_sum = s;
                best_l = l;
                best_r = r;
            }
        }
    }
    cout << best_l << ' ' << best_r << ' ' << best_sum << '\n';
    return 0;
}
