#include "testlib.h"
#include <algorithm>
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);
    int n = opt<int>("n", 10);
    int m = opt<int>("m", 10);
    int lo = opt<int>("lo", -1000000000);
    int hi = opt<int>("hi", 1000000000);
    int qprob = opt<int>("qprob", 50); // percentage of op=2
    std::string mode = opt<std::string>("mode", "random");

    std::cout << n << ' ' << m << '\n';
    for (int i = 1; i <= n; ++i) {
        int v = rnd.next(lo, hi);
        if (mode == "all_neg") v = rnd.next(-1000000000, -1);
        std::cout << v << (i == n ? '\n' : ' ');
    }

    int qcnt = 0;
    for (int i = 1; i <= m; ++i) {
        int op = (rnd.next(1, 100) <= qprob) ? 2 : 1;
        if (i == m && qcnt == 0) op = 2;
        if (mode == "anti_brute") {
            op = (i % 2 == 1) ? 1 : 2;
        }
        if (op == 1) {
            int x = rnd.next(1, n);
            int y = (mode == "all_neg") ? rnd.next(-1000000000, -1) : rnd.next(lo, hi);
            std::cout << 1 << ' ' << x << ' ' << y << '\n';
        } else {
            int l = rnd.next(1, n);
            int r = rnd.next(1, n);
            if (l > r) std::swap(l, r);
            if (mode == "anti_brute" || mode == "wide") {
                l = rnd.next(1, std::max(1, n / 10));
                r = rnd.next(std::min(n, n - n / 10 + 1), n);
                if (l > r) std::swap(l, r);
            }
            ++qcnt;
            std::cout << 2 << ' ' << l << ' ' << r << '\n';
        }
    }
    return 0;
}
