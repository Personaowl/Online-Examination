#include "testlib.h"
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);
    int n = opt<int>("n", 10);
    int maxh = opt<int>("maxh", 1000000000);
    std::string mode = opt<std::string>("mode", "random");

    std::cout << n << '\n';
    for (int i = 1; i <= n; ++i) {
        int h = rnd.next(0, maxh);
        if (mode == "all_zero") h = 0;
        else if (mode == "all_max") h = maxh;
        else if (mode == "inc") h = static_cast<int>(1LL * i * maxh / n);
        else if (mode == "dec") h = static_cast<int>(1LL * (n - i + 1) * maxh / n);
        else if (mode == "valley") h = (i == n / 2) ? 0 : rnd.next(maxh / 2, maxh);
        std::cout << h << (i == n ? '\n' : ' ');
    }
    return 0;
}
