#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);
    int n = inf.readInt(1, 100000, "n");
    inf.readSpace();
    int m = inf.readInt(0, 200000, "m");
    inf.readEoln();

    for (int i = 0; i < m; ++i) {
        inf.readInt(1, n, "u");
        inf.readSpace();
        inf.readInt(1, n, "v");
        inf.readSpace();
        inf.readInt(0, 1000000000, "w");
        inf.readSpace();
        inf.readInt(0, 1000000000, "x");
        inf.readEoln();
    }
    inf.readEof();
    return 0;
}
