#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);
    int l = inf.readInt(1, 10000000, "L");
    inf.readSpace();
    inf.readInt(l, 10000000, "R");
    inf.readEoln();
    inf.readEof();
    return 0;
}
