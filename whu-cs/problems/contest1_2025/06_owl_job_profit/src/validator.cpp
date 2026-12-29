#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);
    int n = inf.readInt(1, 100000, "n");
    inf.readEoln();

    for (int i = 0; i < n; ++i) {
        int x = inf.readInt(0, 999999999, "x");
        inf.readSpace();
        inf.readInt(x + 1, 1000000000, "y");
        inf.readSpace();
        inf.readInt(1, 1000000000, "z");
        inf.readEoln();
    }
    inf.readEof();
    return 0;
}
