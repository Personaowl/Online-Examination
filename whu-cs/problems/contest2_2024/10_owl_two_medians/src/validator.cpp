#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);
    int n = inf.readInt(1, 200000, "n");
    inf.readSpace();
    int m = inf.readInt(1, 200000, "m");
    inf.readEoln();

    int prev = -1000000000;
    for (int i = 1; i <= n; ++i) {
        int x = inf.readInt(-1000000000, 1000000000, "A_i");
        ensuref(i == 1 || x >= prev, "A must be non-decreasing");
        prev = x;
        if (i < n) inf.readSpace();
    }
    inf.readEoln();

    prev = -1000000000;
    for (int i = 1; i <= m; ++i) {
        int x = inf.readInt(-1000000000, 1000000000, "B_i");
        ensuref(i == 1 || x >= prev, "B must be non-decreasing");
        prev = x;
        if (i < m) inf.readSpace();
    }
    inf.readEoln();
    inf.readEof();
    return 0;
}
