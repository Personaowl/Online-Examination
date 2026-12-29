#include "testlib.h"
#include <string>

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);
    std::string s = inf.readToken("[.<>]{1,200000}", "S");
    ensuref(!s.empty() && static_cast<int>(s.size()) <= 200000, "Length out of range");
    inf.readEoln();
    inf.readEof();
    return 0;
}
