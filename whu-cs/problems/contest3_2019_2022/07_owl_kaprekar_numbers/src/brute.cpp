#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    long long lo = 1;
    for (int i = 1; i < n; i++) lo *= 10;
    long long hi = lo * 10;
    vector<long long> ans;
    int digs[12];
    for (long long x = lo; x < hi; x++) {
        long long t = x;
        for (int i = 0; i < n; i++) {
            digs[i] = (int)(t % 10);
            t /= 10;
        }
        sort(digs, digs + n);
        long long mn = 0, mx = 0;
        for (int i = 0; i < n; i++) mn = mn * 10 + digs[i];
        for (int i = n - 1; i >= 0; i--) mx = mx * 10 + digs[i];
        if (mx - mn == x) ans.push_back(x);
    }
    if (ans.empty()) cout << "NONE\n";
    else {
        for (long long x : ans) cout << x << '\n';
    }
    return 0;
}
