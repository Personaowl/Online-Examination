#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

struct Node {
    long long sum, pref, suff, best;
};

vector<long long> a;

Node solve(int l, int r) {
    if (l == r) {
        long long v = a[l];
        return {v, v, v, v};
    }
    int mid = l + (r - l) / 2;
    Node L = solve(l, mid);
    Node R = solve(mid + 1, r);
    Node res;
    res.sum = L.sum + R.sum;
    res.pref = max(L.pref, L.sum + R.pref);
    res.suff = max(R.suff, R.sum + L.suff);
    res.best = max({L.best, R.best, L.suff + R.pref});
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    a.resize(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    cout << solve(0, n - 1).best << '\n';
    return 0;
}
