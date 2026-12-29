#include "testlib.h"
#include <algorithm>
#include <iostream>
#include <string>
#include <tuple>
#include <vector>

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);
    int n = opt<int>("n", 10);
    int maxt = opt<int>("maxt", 1000000000);
    int maxz = opt<int>("maxz", 1000000000);
    std::string mode = opt<std::string>("mode", "random");

    std::vector<std::tuple<int, int, int>> jobs;
    jobs.reserve(n);

    if (mode == "chain") {
        // Adjacent touching intervals [i, i+1] plus overlapping big jobs
        int step = std::max(1, maxt / (n + 2));
        for (int i = 0; i < n; ++i) {
            int x = i * step;
            int y = x + step;
            if (i % 3 == 1 && y + step <= maxt) y += step;
            jobs.emplace_back(x, y, rnd.next(1, maxz));
        }
    } else if (mode == "same_end") {
        for (int i = 0; i < n; ++i) {
            int x = rnd.next(0, std::max(0, maxt - 2));
            int y = maxt;
            jobs.emplace_back(x, y, rnd.next(1, maxz));
        }
    } else if (mode == "dense") {
        int span = std::max(2, std::min(maxt, n / 2 + 2));
        for (int i = 0; i < n; ++i) {
            int x = rnd.next(0, span - 1);
            int y = rnd.next(x + 1, span);
            jobs.emplace_back(x, y, rnd.next(1, maxz));
        }
    } else {
        for (int i = 0; i < n; ++i) {
            int a = rnd.next(0, maxt);
            int b = rnd.next(0, maxt);
            while (a == b) b = rnd.next(0, maxt);
            if (a > b) std::swap(a, b);
            jobs.emplace_back(a, b, rnd.next(1, maxz));
        }
    }

    shuffle(jobs.begin(), jobs.end());
    std::cout << jobs.size() << '\n';
    for (auto [x, y, z] : jobs) {
        std::cout << x << ' ' << y << ' ' << z << '\n';
    }
    return 0;
}
