#include "testlib.h"
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);
    int n = opt<int>("n", 5);
    int m = opt<int>("m", 5);
    std::string mode = opt<std::string>("mode", "random");

    std::vector<int> a(n), b(m);
    if (mode == "disjoint") {
        for (int i = 0; i < n; ++i) a[i] = rnd.next(-1000000000, -1);
        for (int i = 0; i < m; ++i) b[i] = rnd.next(1, 1000000000);
    } else if (mode == "ext") {
        for (int i = 0; i < n; ++i) a[i] = (i == 0 ? -1000000000 : rnd.next(-1000000000, 1000000000));
        for (int i = 0; i < m; ++i) b[i] = (i == m - 1 ? 1000000000 : rnd.next(-1000000000, 1000000000));
    } else if (mode == "equal") {
        int val = rnd.next(-1000000000, 1000000000);
        a.assign(n, val);
        b.assign(m, val);
    } else {
        for (int i = 0; i < n; ++i) a[i] = rnd.next(-1000000000, 1000000000);
        for (int i = 0; i < m; ++i) b[i] = rnd.next(-1000000000, 1000000000);
    }
    std::sort(a.begin(), a.end());
    std::sort(b.begin(), b.end());

    std::cout << n << ' ' << m << '\n';
    for (int i = 0; i < n; ++i) std::cout << a[i] << (i + 1 == n ? '\n' : ' ');
    for (int i = 0; i < m; ++i) std::cout << b[i] << (i + 1 == m ? '\n' : ' ');
    return 0;
}
