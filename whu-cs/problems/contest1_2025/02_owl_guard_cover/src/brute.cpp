#include <algorithm>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

int n, m, k, best_ans;
vector<vector<int>> adj;
vector<int> cov_cnt;

void dfs(int idx, int used, int covered) {
    if (used >= best_ans) return;
    if (covered == k) {
        best_ans = used;
        return;
    }
    if (idx == k) return;

    // Place a guard at idx
    int added = 0;
    for (int v : adj[idx]) {
        if (cov_cnt[v]++ == 0) ++added;
    }
    dfs(idx + 1, used + 1, covered + added);
    for (int v : adj[idx]) {
        --cov_cnt[v];
    }

    // Do not place a guard at idx
    dfs(idx + 1, used, covered);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    if (!(cin >> n >> m)) return 0;
    vector<string> g(n);
    for (int i = 0; i < n; ++i) cin >> g[i];

    vector<pair<int, int>> cells;
    vector<vector<int>> id(n, vector<int>(m, -1));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (g[i][j] == '.') {
                id[i][j] = static_cast<int>(cells.size());
                cells.push_back({i, j});
            }
        }
    }
    k = static_cast<int>(cells.size());
    if (k == 0) {
        cout << 0 << '\n';
        return 0;
    }

    const int dx[5] = {0, 1, -1, 0, 0};
    const int dy[5] = {0, 0, 0, 1, -1};
    adj.assign(k, {});
    for (int idx = 0; idx < k; ++idx) {
        auto [x, y] = cells[idx];
        for (int d = 0; d < 5; ++d) {
            int nx = x + dx[d], ny = y + dy[d];
            if (nx >= 0 && nx < n && ny >= 0 && ny < m && id[nx][ny] != -1) {
                adj[idx].push_back(id[nx][ny]);
            }
        }
    }

    cov_cnt.assign(k, 0);
    best_ans = k;
    dfs(0, 0, 0);
    cout << best_ans << '\n';
    return 0;
}
