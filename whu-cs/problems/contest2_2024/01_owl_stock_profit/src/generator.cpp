#include "testlib.h"
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);
    int n = opt<int>("n", 10);
    int maxp = opt<int>("maxp", 1000000000);
    std::string mode = opt<std::string>("mode", "random");

    std::cout << n << '\n';
    for (int i = 1; i <= n; ++i) {
        int v = rnd.next(0, maxp);
        if (mode == "dec") v = maxp - (i - 1) * (maxp / std::max(1, n));
        else if (mode == "inc") v = (i - 1) * (maxp / std::max(1, n));
        else if (mode == "ext") v = (i == 1 ? 0 : (i == n ? maxp : rnd.next(0, maxp)));
        std::cout << v << (i == n ? '\n' : ' ');
    }
    return 0;
}
