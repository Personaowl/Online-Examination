#include "testlib.h"

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);
    inf.readLong(-1'000'000'000LL, 1'000'000'000LL, "a");
    inf.readSpace();
    inf.readLong(-1'000'000'000LL, 1'000'000'000LL, "b");
    inf.readEoln();
    inf.readEof();
    return 0;
}
