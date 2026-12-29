#include <algorithm>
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
    long long x;
    cin >> x;

    sort(a.begin(), a.end());
    int l = 0, r = n - 1;
    while (l < r) {
        long long s = a[l] + a[r];
        if (s == x) {
            cout << a[l] << ' ' << a[r] << '\n';
            return 0;
        } else if (s < x) {
            ++l;
        } else {
            --r;
        }
    }
    cout << "error\n";
    return 0;
}
