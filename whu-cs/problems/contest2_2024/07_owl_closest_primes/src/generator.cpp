#include "testlib.h"
#include <iostream>

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);
    int l = opt<int>("l", 1);
    int r = opt<int>("r", 100);
    std::cout << l << ' ' << r << '\n';
    return 0;
}
