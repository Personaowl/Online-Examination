#include "testlib.h"
#include <iostream>
#include <string>
#include <vector>

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);
    int n = opt<int>("n", 10);
    int lim = opt<int>("lim", 1000000000);
    std::string mode = opt<std::string>("mode", "random");

    std::vector<int> a;
    a.reserve(n);
    if (mode == "all_zero") {
        a.assign(n, 0);
    } else if (mode == "all_pos") {
        for (int i = 0; i < n; ++i) a.push_back(rnd.next(1, lim));
    } else if (mode == "ext") {
        a.push_back(-1000000000);
        a.push_back(1000000000);
        a.push_back(0);
        while (static_cast<int>(a.size()) < n) a.push_back(rnd.next(-lim, lim));
    } else {
        // Plant ~20 zero-sum triplets then fill randomly
        int plant = std::min(n / 3, 25);
        for (int i = 0; i < plant; ++i) {
            int x = rnd.next(-lim / 2, lim / 2);
            int y = rnd.next(-lim / 2, lim / 2);
            int z = -(x + y);
            a.push_back(x);
            a.push_back(y);
            a.push_back(z);
        }
        while (static_cast<int>(a.size()) < n) a.push_back(rnd.next(-lim, lim));
    }
    shuffle(a.begin(), a.end());
    std::cout << n << '\n';
    for (int i = 0; i < n; ++i) {
        std::cout << a[i] << (i + 1 == n ? '\n' : ' ');
    }
    return 0;
}
