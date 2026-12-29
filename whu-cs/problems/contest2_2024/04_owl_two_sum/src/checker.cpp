#include "testlib.h"
#include <map>
#include <string>

int main(int argc, char* argv[]) {
    registerTestlibCmd(argc, argv);

    int n = inf.readInt();
    std::map<long long, int> cnt;
    for (int i = 0; i < n; ++i) {
        long long v = inf.readLong();
        cnt[v]++;
    }
    long long x = inf.readLong();

    std::string jtok = ans.readToken();
    std::string otok = ouf.readToken();

    if (otok == "error") {
        if (!ouf.seekEof()) quitf(_pe, "Extra tokens after error");
        if (jtok == "error") {
            quitf(_ok, "No solution (error)");
        } else {
            quitf(_wa, "Contestant output error, but a valid pair exists");
        }
    }

    long long u = stringToLongLong(ouf, otok.c_str());
    long long v = ouf.readLong();
    if (!ouf.seekEof()) quitf(_pe, "Extra tokens after pair");

    if (u + v != x) {
        quitf(_wa, "Sum mismatch: %lld + %lld != %lld", u, v, x);
    }
    if (u == v) {
        if (cnt[u] < 2) {
            quitf(_wa, "Value %lld does not appear twice in array", u);
        }
    } else {
        if (cnt[u] < 1 || cnt[v] < 1) {
            quitf(_wa, "Pair (%lld, %lld) not present in array", u, v);
        }
    }

    if (jtok == "error") {
        quitf(_fail, "Contestant found valid pair (%lld, %lld), but jury said error", u, v);
    }
    quitf(_ok, "Valid pair (%lld, %lld)", u, v);
}
