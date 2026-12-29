#include "testlib.h"
#include <vector>

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);
    int n = inf.readInt(1, 100000, "n");
    inf.readSpace();
    int m = inf.readInt(0, 200000, "m");
    inf.readSpace();
    int ks = inf.readInt(1, n, "k_s");
    inf.readSpace();
    int kt = inf.readInt(1, n, "k_t");
    inf.readEoln();

    std::vector<char> used_s(n + 1, 0), used_t(n + 1, 0);
    for (int i = 0; i < ks; ++i) {
        int s = inf.readInt(1, n, "s_i");
        ensuref(!used_s[s], "Duplicate source vertex");
        used_s[s] = 1;
        if (i + 1 < ks) inf.readSpace();
    }
    inf.readEoln();

    for (int i = 0; i < kt; ++i) {
        int t = inf.readInt(1, n, "t_i");
        ensuref(!used_t[t], "Duplicate target vertex");
        used_t[t] = 1;
        if (i + 1 < kt) inf.readSpace();
    }
    inf.readEoln();

    for (int i = 0; i < m; ++i) {
        inf.readInt(1, n, "u");
        inf.readSpace();
        inf.readInt(1, n, "v");
        inf.readSpace();
        inf.readInt(0, 1000000000, "w");
        inf.readEoln();
    }
    inf.readEof();
    return 0;
}
