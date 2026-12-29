#include "testlib.h"
#include <set>
#include <utility>
using namespace std;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);
    int n = inf.readInt(1, 200000, "n");
    inf.readEoln();
    set<pair<int, int>> seen;
    for (int i = 0; i < n; i++) {
        int d = inf.readInt(1, 1000000000, "d_i");
        inf.readSpace();
        int s = inf.readInt(1, 1000000000, "s_i");
        inf.readEoln();
        ensuref(seen.insert({d, s}).second, "duplicate (d, s) pair");
    }
    inf.readEof();
    return 0;
}
