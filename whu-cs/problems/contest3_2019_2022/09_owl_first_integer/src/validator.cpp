#include "testlib.h"
#include <string>
using namespace std;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);
    int T = inf.readInt(1, 1000, "T");
    inf.readEoln();
    long long total = 0;
    for (int i = 0; i < T; i++) {
        string s = inf.readLine();
        ensuref(!s.empty() && s.size() <= 200000, "invalid line length");
        ensuref(s.front() != ' ' && s.back() != ' ', "leading/trailing space");
        for (size_t k = 0; k < s.size(); k++) {
            unsigned char c = (unsigned char)s[k];
            ensuref(c >= 32 && c <= 126, "non-printable character %d", (int)c);
            if (k > 0) ensuref(!(s[k] == ' ' && s[k - 1] == ' '), "consecutive spaces");
        }
        total += (long long)s.size();
        ensuref(total <= 200000, "sum |S| exceeds 200000");
    }
    inf.readEof();
    return 0;
}
