#include "testlib.h"
#include <string>

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);
    std::string s = inf.readToken("[0-9]{1,100000}", "S");
    ensuref(!s.empty() && static_cast<int>(s.size()) <= 100000, "Length out of range");
    inf.readEoln();
    inf.readEof();
    return 0;
}
