#include "testlib.h"
#include <string>

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);
    int n = inf.readInt(1, 10, "N");
    inf.readSpace();
    int m = inf.readInt(1, 10, "M");
    inf.readEoln();

    for (int i = 0; i < n; ++i) {
        std::string row = inf.readToken("[.#]{1,10}", "row");
        ensuref(static_cast<int>(row.size()) == m, "Row length must equal M");
        inf.readEoln();
    }
    inf.readEof();
    return 0;
}
