#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);
    int T = inf.readInt(1, 10, "T");
    inf.readEoln();

    long long sum_k = 0;
    for (int tc = 0; tc < T; ++tc) {
        int k = inf.readInt(1, 100000, "k");
        inf.readEoln();
        sum_k += k;
        for (int i = 0; i < k; ++i) {
            inf.readInt(1, 1000000000, "x");
            inf.readSpace();
            inf.readInt(1, 1000000000, "y");
            inf.readSpace();
            inf.readInt(0, 1, "op");
            inf.readEoln();
        }
    }
    ensuref(sum_k <= 200000, "Sum of k must not exceed 200000");
    inf.readEof();
    return 0;
}
