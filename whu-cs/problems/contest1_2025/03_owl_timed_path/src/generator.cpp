#include "testlib.h"
#include <algorithm>
#include <iostream>
#include <string>
#include <tuple>
#include <vector>

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);
    int n = opt<int>("n", 10);
    int m = opt<int>("m", 20);
    int maxw = opt<int>("maxw", 1000000000);
    int maxx = opt<int>("maxx", 1000000000);
    std::string mode = opt<std::string>("mode", "random");

    std::vector<std::tuple<int, int, int, int>> edges;
    edges.reserve(m);

    if (mode == "chain" && n >= 2 && m >= n - 1) {
        long long cur_t = 0;
        int step_max = std::max(1, maxx / std::max(1, n));
        for (int i = 1; i < n; ++i) {
            int wait = rnd.next(0, std::min(step_max / 2, 100));
            long long x = std::min<long long>(maxx, cur_t + wait);
            int w = rnd.next(0, std::min(maxw, std::max(1, step_max / 2)));
            edges.emplace_back(i, i + 1, w, static_cast<int>(x));
            cur_t = x + w;
            if (cur_t > maxx) cur_t = maxx;
        }
    } else if (mode == "layered" && n >= 4 && m >= n - 1) {
        // Plant a guaranteed feasible path with tight departure times
        int k = std::min(n - 1, std::max(2, m / 10));
        std::vector<int> path = {1};
        std::vector<int> mid;
        for (int i = 2; i < n; ++i) mid.push_back(i);
        shuffle(mid.begin(), mid.end());
        for (int i = 0; i < k - 1 && i < static_cast<int>(mid.size()); ++i) {
            path.push_back(mid[i]);
        }
        path.push_back(n);

        long long cur_t = 0;
        int step = std::max(1, maxx / std::max(1, static_cast<int>(path.size()) + 1));
        for (size_t i = 0; i + 1 < path.size(); ++i) {
            long long x = std::min<long long>(maxx, cur_t + rnd.next(0, std::max(0, step / 2)));
            int w = rnd.next(1, std::max(1, std::min(maxw, step / 2)));
            edges.emplace_back(path[i], path[i + 1], w, static_cast<int>(x));
            cur_t = std::min<long long>(maxx, x + w);
        }
    }

    while (static_cast<int>(edges.size()) < m) {
        int u = rnd.next(1, n);
        int v = rnd.next(1, n);
        if (mode == "unreachable" && v == n) {
            v = (n > 1) ? rnd.next(1, n - 1) : 1;
        }
        int w = rnd.next(0, maxw);
        int x = rnd.next(0, maxx);
        edges.emplace_back(u, v, w, x);
    }

    shuffle(edges.begin(), edges.end());
    std::cout << n << ' ' << edges.size() << '\n';
    for (auto [u, v, w, x] : edges) {
        std::cout << u << ' ' << v << ' ' << w << ' ' << x << '\n';
    }
    return 0;
}
