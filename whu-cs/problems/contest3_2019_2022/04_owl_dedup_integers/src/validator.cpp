#include "testlib.h"
using namespace std;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);
    int T = inf.readInt(1, 100, "T");
    inf.readEoln();
    long long sum_n = 0;
    for (int t = 0; t < T; t++) {
        int n = inf.readInt(1, 200000, "N");
        inf.readEoln();
        sum_n += n;
        ensuref(sum_n <= 200000, "sum N exceeds 200000");
        for (int i = 0; i < n; i++) {
            if (i) inf.readSpace();
            inf.readInt(-1000000000, 1000000000, "a_i");
        }
        inf.readEoln();
    }
    inf.readEof();
    return 0;
}
