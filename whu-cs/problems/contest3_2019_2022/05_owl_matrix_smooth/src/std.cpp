#include <cstdio>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<vector<long long>> a(n, vector<long long>(m));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> a[i][j];

    const int dr[5] = {0, -1, 1, 0, 0};
    const int dc[5] = {0, 0, 0, -1, 1};
    string out;
    out.reserve((size_t)n * m * 12);
    char buf[64];
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            long long sum = 0;
            int cnt = 0;
            for (int d = 0; d < 5; d++) {
                int nr = i + dr[d], nc = j + dc[d];
                if (nr >= 0 && nr < n && nc >= 0 && nc < m) {
                    sum += a[nr][nc];
                    cnt++;
                }
            }
            if (j) out.push_back(' ');
            int len = snprintf(buf, sizeof(buf), "%.2f", (double)sum / cnt);
            out.append(buf, len);
        }
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
