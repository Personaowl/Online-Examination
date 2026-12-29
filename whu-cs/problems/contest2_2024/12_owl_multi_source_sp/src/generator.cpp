#include "testlib.h"
#include <algorithm>
#include <iostream>
#include <numeric>
#include <string>
#include <tuple>
#include <vector>

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);
    int n = opt<int>("n", 10);
    int m = opt<int>("m", 20);
    int ks = std::min(n, opt<int>("ks", 2));
    int kt = std::min(n, opt<int>("kt", 2));
    int maxw = opt<int>("maxw", 1000000000);
    std::string mode = opt<std::string>("mode", "random");

    std::vector<int> perm(n);
    std::iota(perm.begin(), perm.end(), 1);
    shuffle(perm.begin(), perm.end());

    std::vector<int> sources(perm.begin(), perm.begin() + ks);
    std::vector<int> targets;
    if (mode == "overlap") {
        targets.assign(perm.begin(), perm.begin() + kt);
    } else if (ks + kt <= n) {
        targets.assign(perm.end() - kt, perm.end());
    } else {
        shuffle(perm.begin(), perm.end());
        targets.assign(perm.begin(), perm.begin() + kt);
    }

    std::vector<std::tuple<int, int, int>> edges;
    edges.reserve(m);
    if (mode == "chain" && n >= 2 && m >= n - 1) {
        // Long chain from sources[0] -> ... -> targets[0]
        std::vector<char> in_s(n + 1, 0), in_t(n + 1, 0);
        for (int s : sources) in_s[s] = 1;
        for (int t : targets) in_t[t] = 1;
        std::vector<int> mid;
        for (int i = 1; i <= n; ++i) {
            if (!in_s[i] && !in_t[i]) mid.push_back(i);
        }
        int prev = sources[0];
        for (int x : mid) {
            edges.emplace_back(prev, x, rnd.next(maxw / 2, maxw));
            prev = x;
        }
        edges.emplace_back(prev, targets[0], rnd.next(maxw / 2, maxw));
    }

    while (static_cast<int>(edges.size()) < m) {
        int u = rnd.next(1, n);
        int v = rnd.next(1, n);
        if (mode == "unreachable" && ks + kt <= n) {
            // Only connect inside first half [0..ks-1] and separately inside rest
            if (rnd.next(0, 1) == 0) {
                u = perm[rnd.next(0, ks - 1)];
                v = perm[rnd.next(0, ks - 1)];
            } else {
                u = perm[rnd.next(ks, n - 1)];
                v = perm[rnd.next(ks, n - 1)];
            }
        }
        edges.emplace_back(u, v, rnd.next(0, maxw));
    }

    shuffle(edges.begin(), edges.end());
    std::cout << n << ' ' << edges.size() << ' ' << ks << ' ' << kt << '\n';
    for (int i = 0; i < ks; ++i) std::cout << sources[i] << (i + 1 == ks ? '\n' : ' ');
    for (int i = 0; i < kt; ++i) std::cout << targets[i] << (i + 1 == kt ? '\n' : ' ');
    for (auto [u, v, w] : edges) std::cout << u << ' ' << v << ' ' << w << '\n';
    return 0;
}
