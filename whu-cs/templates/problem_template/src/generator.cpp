#include "testlib.h"
#include <iostream>

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);
    long long lo = opt<long long>("lo", -1'000'000'000LL);
    long long hi = opt<long long>("hi", 1'000'000'000LL);
    long long a = rnd.next(lo, hi);
    long long b = rnd.next(lo, hi);
    std::cout << a << ' ' << b << '\n';
    return 0;
}
