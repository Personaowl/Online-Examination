#include "testlib.h"
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);
    int n = opt<int>("n", 10);
    std::string mode = opt<std::string>("mode", "random");
    std::string s(n, '.');
    for (int i = 0; i < n; ++i) {
        if (mode == "forward") s[i] = '.';
        else if (mode == "left_spin") s[i] = '<';
        else if (mode == "right_spin") s[i] = '>';
        else if (mode == "south") s[i] = (i == 0 ? '>' : '.');
        else s[i] = ".<>"[rnd.next(0, 2)];
    }
    std::cout << s << '\n';
    return 0;
}
