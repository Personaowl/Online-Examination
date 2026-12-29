#include <cstdio>
#include <cstdlib>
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

    // O(n^2 m^2) brute force scanning entire matrix for Manhattan distance <= 1
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            long long sum = 0;
            int cnt = 0;
            for (int r = 0; r < n; r++) {
                for (int c = 0; c < m; c++) {
                    if (abs(r - i) + abs(c - j) <= 1) {
                        sum += a[r][c];
                        cnt++;
                    }
                }
            }
            if (j) putchar(' ');
            printf("%.2f", (double)sum / cnt);
        }
        putchar('\n');
    }
    return 0;
}
