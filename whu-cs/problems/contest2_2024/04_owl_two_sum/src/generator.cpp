#include "testlib.h"
#include <iostream>
#include <string>
#include <vector>

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);
    int n = opt<int>("n", 10);
    std::string mode = opt<std::string>("mode", "yes");

    std::vector<int> a(n);
    long long x = 0;
    if (mode == "no") {
        // All even numbers, odd target -> guaranteed error
        for (int i = 0; i < n; ++i) a[i] = rnd.next(-500000000, 500000000) * 2;
        x = static_cast<long long>(rnd.next(-999999999, 999999999)) * 2 + 1;
        if (x > 2000000000LL) x = 1999999999LL;
        if (x < -2000000000LL) x = -1999999999LL;
    } else if (mode == "same_val") {
        // Plant exact duplicate pair at ends, plus extreme values
        for (int i = 0; i < n; ++i) a[i] = rnd.next(-1000000000, 1000000000);
        if (n >= 2) {
            int val = rnd.next(-1000000000, 1000000000);
            a[0] = val;
            a[n - 1] = val;
            x = 2LL * val;
        }
    } else if (mode == "ext_max") {
        for (int i = 0; i < n; ++i) a[i] = rnd.next(-1000000000, 999999999);
        if (n >= 2) {
            a[0] = 1000000000;
            a[1] = 1000000000;
            x = 2000000000LL;
        }
    } else if (mode == "ext_min") {
        for (int i = 0; i < n; ++i) a[i] = rnd.next(-999999999, 1000000000);
        if (n >= 2) {
            a[0] = -1000000000;
            a[1] = -1000000000;
            x = -2000000000LL;
        }
    } else {
        for (int i = 0; i < n; ++i) a[i] = rnd.next(-1000000000, 1000000000);
        if (n >= 2) {
            int i = rnd.next(0, n - 1);
            int j = rnd.next(0, n - 2);
            if (j >= i) ++j;
            x = static_cast<long long>(a[i]) + a[j];
        } else {
            x = 2LL * a[0]; // single element cannot pair with itself
        }
    }

    shuffle(a.begin(), a.end());
    std::cout << n << '\n';
    for (int i = 0; i < n; ++i) {
        std::cout << a[i] << (i + 1 == n ? '\n' : ' ');
    }
    std::cout << x << '\n';
    return 0;
}
