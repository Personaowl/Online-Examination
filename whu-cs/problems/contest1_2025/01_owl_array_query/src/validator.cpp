#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);
    int n = inf.readInt(1, 100000, "N");
    inf.readSpace();
    int m = inf.readInt(1, 100000, "M");
    inf.readEoln();

    for (int i = 1; i <= n; ++i) {
        inf.readInt(-1000000000, 1000000000, "A_i");
        if (i < n) inf.readSpace();
    }
    inf.readEoln();

    int qcnt = 0;
    for (int i = 1; i <= m; ++i) {
        int op = inf.readInt(1, 2, "op");
        inf.readSpace();
        if (op == 1) {
            inf.readInt(1, n, "x");
            inf.readSpace();
            inf.readInt(-1000000000, 1000000000, "y");
        } else {
            int x = inf.readInt(1, n, "x");
            inf.readSpace();
            inf.readInt(x, n, "y");
            ++qcnt;
        }
        inf.readEoln();
    }
    ensuref(qcnt >= 1, "At least one query operation is required");
    inf.readEof();
    return 0;
}
