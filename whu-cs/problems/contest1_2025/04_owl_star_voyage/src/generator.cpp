#include "testlib.h"
#include <algorithm>
#include <iostream>
#include <string>
#include <tuple>
#include <vector>

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);
    int n = opt<int>("n", 10);
    int m = opt<int>("m", 15);
    int maxg = opt<int>("maxg", 1000000000);
    int maxw = opt<int>("maxw", 1000000000);
    std::string mode = opt<std::string>("mode", "random");

    std::cout << n << '\n';
    for (int i = 1; i <= n; ++i) {
        int g = rnd.next(0, maxg);
        if (mode == "alt_g") g = (i % 2 == 0) ? 0 : maxg;
        std::cout << g << (i == n ? '\n' : ' ');
    }

    std::vector<std::tuple<int, int, int>> edges;
    edges.reserve(m);

    if (mode == "chain" && n >= 2 && m >= n - 1) {
        for (int i = 1; i < n; ++i) {
            edges.emplace_back(i, i + 1, rnd.next(maxw / 2, maxw));
        }
    } else if (mode != "unreachable" && n >= 2 && m >= n - 1) {
        // Random spanning tree to ensure connectivity
        for (int i = 2; i <= n; ++i) {
            int p = rnd.next(1, i - 1);
            edges.emplace_back(p, i, rnd.next(0, maxw));
        }
    }

    int s = 1, e = n;
    if (mode == "same_se") {
        s = rnd.next(1, n);
        e = s;
    } else if (mode == "random") {
        s = rnd.next(1, n);
        e = rnd.next(1, n);
    }

    while (static_cast<int>(edges.size()) < m) {
        int u = rnd.next(1, n);
        int v = rnd.next(1, n);
        if (mode == "unreachable" && n >= 2) {
            // Keep node n isolated
            u = rnd.next(1, n - 1);
            v = rnd.next(1, n - 1);
        }
        edges.emplace_back(u, v, rnd.next(0, maxw));
    }

    shuffle(edges.begin(), edges.end());
    std::cout << edges.size() << '\n';
    for (auto [u, v, w] : edges) {
        std::cout << u << ' ' << v << ' ' << w << '\n';
    }
    std::cout << s << ' ' << e << '\n';
    return 0;
}
