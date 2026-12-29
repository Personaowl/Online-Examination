#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);
    int n = inf.readInt(1, 200000, "n");
    inf.readEoln();
    for (int i = 1; i <= n; ++i) {
        inf.readInt(-1000000000, 1000000000, "a_i");
        if (i < n) inf.readSpace();
    }
    inf.readEoln();
    inf.readLong(-2000000000LL, 2000000000LL, "x");
    inf.readEoln();
    inf.readEof();
    return 0;
}
