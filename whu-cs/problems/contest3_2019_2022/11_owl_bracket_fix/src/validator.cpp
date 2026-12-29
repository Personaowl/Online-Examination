#include "testlib.h"
#include <string>
using namespace std;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);
    string s = inf.readToken();
    ensuref(!s.empty() && s.size() <= 200000, "invalid S length");
    for (char c : s) {
        ensuref(c == '(' || c == ')' || c == '[' || c == ']' || c == '{' || c == '}',
                "invalid bracket char '%c'", c);
    }
    inf.readEoln();
    inf.readEof();
    return 0;
}
