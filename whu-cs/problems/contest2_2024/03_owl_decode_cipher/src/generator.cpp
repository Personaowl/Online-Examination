#include "testlib.h"
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);
    int n = opt<int>("n", 10);
    std::string mode = opt<std::string>("mode", "random");
    std::string s(n, '1');
    for (int i = 0; i < n; ++i) {
        if (mode == "all_one") s[i] = '1';
        else if (mode == "all_zero") s[i] = '0';
        else if (mode == "max_branch") s[i] = (rnd.next(0, 1) == 0) ? '1' : '2';
        else if (mode == "twos_and_sixes") s[i] = "01256"[rnd.next(0, 4)];
        else s[i] = static_cast<char>('0' + rnd.next(0, 9));
    }
    std::cout << s << '\n';
    return 0;
}
