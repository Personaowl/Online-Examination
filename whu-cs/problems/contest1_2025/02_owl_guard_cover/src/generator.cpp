#include "testlib.h"
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);
    int n = opt<int>("n", 4);
    int m = opt<int>("m", 4);
    int wall_pct = opt<int>("wall", 25);
    std::string mode = opt<std::string>("mode", "random");

    std::cout << n << ' ' << m << '\n';
    for (int i = 0; i < n; ++i) {
        std::string row(m, '.');
        for (int j = 0; j < m; ++j) {
            if (mode == "all_wall") {
                row[j] = '#';
            } else if (mode == "all_empty") {
                row[j] = '.';
            } else if (mode == "checker") {
                row[j] = ((i + j) % 2 == 0) ? '.' : '#';
            } else {
                row[j] = (rnd.next(1, 100) <= wall_pct) ? '#' : '.';
            }
        }
        std::cout << row << '\n';
    }
    return 0;
}
