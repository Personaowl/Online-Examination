#include "testlib.h"
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);
    int n = opt<int>("n", 10);
    int lim = opt<int>("lim", 1000000000);
    std::string mode = opt<std::string>("mode", "random");

    std::cout << n << '\n';
    for (int i = 1; i <= n; ++i) {
        int v = rnd.next(-lim, lim);
        if (mode == "all_neg") v = rnd.next(-lim, -1);
        else if (mode == "all_zero") v = 0;
        else if (mode == "ties") v = (i % 4 == 1 ? 0 : (i % 4 == 2 ? 5 : (i % 4 == 3 ? 0 : -10)));
        else if (mode == "ext") v = (i == 1 ? -1000000000 : (i == n ? 1000000000 : rnd.next(-lim, lim)));
        std::cout << v << (i == n ? '\n' : ' ');
    }
    return 0;
}
