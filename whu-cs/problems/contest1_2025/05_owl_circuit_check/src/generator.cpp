#include "testlib.h"
#include <algorithm>
#include <iostream>
#include <set>
#include <string>
#include <tuple>
#include <vector>

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);
    int T = opt<int>("T", 5);
    int k = opt<int>("k", 100);
    int maxv = opt<int>("maxv", 1000000000);
    std::string mode = opt<std::string>("mode", "mixed");

    std::cout << T << '\n';
    for (int tc = 0; tc < T; ++tc) {
        // Pick a pool of distinct node IDs in [1, maxv]
        int num_nodes = std::min(maxv, std::max(4, k / 2));
        std::vector<int> ids;
        ids.reserve(num_nodes);
        if (maxv <= 200000 && num_nodes * 2 >= maxv) {
            for (int i = 1; i <= maxv; ++i) ids.push_back(i);
            shuffle(ids.begin(), ids.end());
            ids.resize(num_nodes);
        } else {
            std::set<int> used;
            while (static_cast<int>(ids.size()) < num_nodes) {
                int v = rnd.next(1, maxv);
                if (used.insert(v).second) ids.push_back(v);
            }
        }

        // Partition nodes into 2..5 components so we can construct clean YES or single-edge NO cases
        int comps = std::min(num_nodes, rnd.next(2, 5));
        std::vector<std::vector<int>> groups(comps);
        for (int i = 0; i < num_nodes; ++i) {
            groups[i % comps].push_back(ids[i]);
        }

        bool make_no = (mode == "all_no") || (mode == "mixed" && (tc % 2 == 1));
        std::vector<std::tuple<int, int, int>> ops;
        ops.reserve(k);

        // Add spanning chains inside components (op=1)
        for (int g = 0; g < comps; ++g) {
            for (size_t i = 0; i + 1 < groups[g].size() && static_cast<int>(ops.size()) < k - 1; ++i) {
                ops.emplace_back(groups[g][i], groups[g][i + 1], 1);
            }
        }

        // Fill remaining with valid cross-group op=0 and in-group op=1
        while (static_cast<int>(ops.size()) < k - 1) {
            if (rnd.next(0, 1) == 0 && comps >= 2) {
                int g1 = rnd.next(0, comps - 1);
                int g2 = rnd.next(0, comps - 2);
                if (g2 >= g1) ++g2;
                int u = groups[g1][rnd.next(0, static_cast<int>(groups[g1].size()) - 1)];
                int v = groups[g2][rnd.next(0, static_cast<int>(groups[g2].size()) - 1)];
                ops.emplace_back(u, v, 0);
            } else {
                int g1 = rnd.next(0, comps - 1);
                int u = groups[g1][rnd.next(0, static_cast<int>(groups[g1].size()) - 1)];
                int v = groups[g1][rnd.next(0, static_cast<int>(groups[g1].size()) - 1)];
                ops.emplace_back(u, v, 1);
            }
        }

        // Final constraint: either consistent or a deliberate contradiction
        if (make_no) {
            if (mode == "self_conflict" && tc == 0) {
                ops.emplace_back(ids[0], ids[0], 0);
            } else {
                int g1 = 0;
                int u = groups[g1].front();
                int v = groups[g1].back();
                ops.emplace_back(u, v, 0);
            }
        } else {
            if (comps >= 2) {
                ops.emplace_back(groups[0][0], groups[1][0], 0);
            } else {
                ops.emplace_back(ids[0], ids[0], 1);
            }
        }

        shuffle(ops.begin(), ops.end());
        std::cout << ops.size() << '\n';
        for (auto [x, y, op] : ops) {
            std::cout << x << ' ' << y << ' ' << op << '\n';
        }
    }
    return 0;
}
