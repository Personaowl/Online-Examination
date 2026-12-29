#include "testlib.h"
#include <string>
using namespace std;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);
    string s = inf.readToken("[a-z]{1,500000}", "S");
    inf.readEoln();
    string p = inf.readToken("[a-z]{1,500000}", "P");
    inf.readEoln();
    inf.readEof();
    return 0;
}
