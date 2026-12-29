#include <algorithm>
#include <iostream>
#include <limits>
#include <vector>

using namespace std;

int n;
vector<long long> t;
vector<char> on_left;
long long best_ans;

// Pure backtracking DFS with O(n) memory: passes Subtask 1 (n <= 8), cleanly TLEs on Subtask 2/3.
void dfs(int left_cnt, bool torch_left, long long cost) {
    if (cost >= best_ans) return;
    if (left_cnt == 0) {
        best_ans = cost;
        return;
    }
    if (torch_left) {
        if (left_cnt == 1) {
            for (int i = 0; i < n; ++i) {
                if (on_left[i]) {
                    dfs(0, false, cost + t[i]);
                    return;
                }
            }
        }
        // Always send 2 owls forward when left_cnt >= 2
        for (int i = 0; i < n; ++i) {
            if (!on_left[i]) continue;
            for (int j = i + 1; j < n; ++j) {
                if (!on_left[j]) continue;
                on_left[i] = on_left[j] = 0;
                dfs(left_cnt - 2, false, cost + max(t[i], t[j]));
                on_left[i] = on_left[j] = 1;
            }
        }
    } else {
        // Send 1 owl back with the torch
        for (int i = 0; i < n; ++i) {
            if (on_left[i]) continue;
            on_left[i] = 1;
            dfs(left_cnt + 1, true, cost + t[i]);
            on_left[i] = 0;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    if (!(cin >> n)) return 0;
    t.resize(n);
    for (int i = 0; i < n; ++i) cin >> t[i];
    sort(t.begin(), t.end());

    on_left.assign(n, 1);
    best_ans = numeric_limits<long long>::max();
    dfs(n, true, 0);
    cout << best_ans << '\n';
    return 0;
}
