#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

int n;
int cnt[10];
long long p10_lo, p10_hi;
vector<long long> ans;

void dfs(int d, int rem) {
    if (d == 9) {
        cnt[9] = rem;
        long long hi = 0, lo = 0;
        for (int k = 9; k >= 0; k--) {
            for (int c = 0; c < cnt[k]; c++) hi = hi * 10 + k;
        }
        for (int k = 0; k <= 9; k++) {
            for (int c = 0; c < cnt[k]; c++) lo = lo * 10 + k;
        }
        long long diff = hi - lo;
        if (diff >= p10_lo && diff < p10_hi) {
            int tmp[10] = {0};
            long long x = diff;
            for (int i = 0; i < n; i++) {
                tmp[x % 10]++;
                x /= 10;
            }
            bool same = true;
            for (int k = 0; k < 10; k++) {
                if (tmp[k] != cnt[k]) { same = false; break; }
            }
            if (same) ans.push_back(diff);
        }
        cnt[9] = 0;
        return;
    }
    for (int c = 0; c <= rem; c++) {
        cnt[d] = c;
        dfs(d + 1, rem - c);
    }
    cnt[d] = 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!(cin >> n)) return 0;
    p10_lo = 1;
    for (int i = 1; i < n; i++) p10_lo *= 10;
    p10_hi = p10_lo * 10;
    dfs(0, n);
    sort(ans.begin(), ans.end());
    ans.erase(unique(ans.begin(), ans.end()), ans.end());
    if (ans.empty()) {
        cout << "NONE\n";
    } else {
        for (long long x : ans) cout << x << '\n';
    }
    return 0;
}
