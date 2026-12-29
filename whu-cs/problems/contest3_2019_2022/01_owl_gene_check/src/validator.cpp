#include "testlib.h"
#include <string>
using namespace std;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);
    int T = inf.readInt(1, 10000, "T");
    inf.readEoln();
    long long total = 0;
    for (int i = 0; i < T; i++) {
        string s = inf.readToken("[ACGT]{1,300000}", "S");
        inf.readEoln();
        total += (long long)s.size();
        ensuref(total <= 300000, "sum |S| exceeds 300000");
    }
    inf.readEof();
    return 0;
}
