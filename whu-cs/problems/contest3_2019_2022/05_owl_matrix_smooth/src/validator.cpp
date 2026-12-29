#include "testlib.h"
using namespace std;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);
    int n = inf.readInt(1, 400, "n");
    inf.readSpace();
    int m = inf.readInt(1, 400, "m");
    inf.readEoln();
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (j) inf.readSpace();
            inf.readInt(0, 1000000, "a_ij");
        }
        inf.readEoln();
    }
    inf.readEof();
    return 0;
}
