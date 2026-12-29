#include "testlib.h"
#include <iostream>
#include <string>
#include <vector>

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);
    int n = opt<int>("n", 10);
    int maxt = opt<int>("maxt", 1000000000);
    std::string mode = opt<std::string>("mode", "random");

    std::vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        if (mode == "all_one") a[i] = 1;
        else if (mode == "all_max") a[i] = maxt;
        else if (mode == "two_fast") a[i] = (i < 2) ? rnd.next(1, 5) : rnd.next(maxt / 2, maxt);
        else if (mode == "one_fast") a[i] = (i == 0) ? 1 : rnd.next(maxt / 2, maxt);
        else a[i] = rnd.next(1, maxt);
    }
    shuffle(a.begin(), a.end());
    std::cout << n << '\n';
    for (int i = 0; i < n; ++i) {
        std::cout << a[i] << (i + 1 == n ? '\n' : ' ');
    }
    return 0;
}
