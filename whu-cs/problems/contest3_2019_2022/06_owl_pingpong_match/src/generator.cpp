#include "testlib.h"
#include <iostream>
#include <utility>
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);
    int n = atoi(argv[1]);
    string mode = argv[2];
    vector<pair<int, int>> edges;
    if (mode == "empty") {
        // m = 0
    } else if (mode == "derangement") {
        for (int i = 1; i <= n; i++) edges.push_back({i, i});
    } else if (mode == "impossible") {
        for (int j = 1; j <= n; j++) edges.push_back({1, j});
        for (int i = 2; i <= n; i++) edges.push_back({i, i});
    } else if (mode == "full") {
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= n; j++)
                edges.push_back({i, j});
    } else if (mode == "sparse") {
        int m = min(n * n, n * 3);
        for (int i = 0; i < m; i++) edges.push_back({rnd.next(1, n), rnd.next(1, n)});
    } else {
        // dense but keep at least 1 valid matching
        vector<int> p(n);
        for (int i = 0; i < n; i++) p[i] = i + 1;
        shuffle(p.begin(), p.end());
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                if (j == p[i - 1]) continue;
                if (rnd.next(0, 99) < 65) edges.push_back({i, j});
            }
        }
    }
    cout << n << ' ' << edges.size() << '\n';
    for (auto& e : edges) cout << e.first << ' ' << e.second << '\n';
    return 0;
}
