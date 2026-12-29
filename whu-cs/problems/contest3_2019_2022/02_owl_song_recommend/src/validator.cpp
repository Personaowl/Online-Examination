#include "testlib.h"
#include <set>
#include <string>
using namespace std;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);
    int n = inf.readInt(1, 5000, "n");
    inf.readEoln();
    long long sum_k = 0;
    for (int i = 0; i < n; i++) {
        int k = inf.readInt(1, 200000, "k_i");
        sum_k += k;
        ensuref(sum_k <= 200000, "sum k_i exceeds 200000");
        set<string> seen;
        for (int j = 0; j < k; j++) {
            inf.readSpace();
            string s = inf.readToken("[a-z0-9_]{1,16}", "song");
            ensuref(seen.insert(s).second, "duplicate song in customer %d", i + 1);
        }
        inf.readEoln();
    }
    int q = inf.readInt(1, 50000, "q");
    set<string> seen_q;
    for (int i = 0; i < q; i++) {
        inf.readSpace();
        string s = inf.readToken("[a-z0-9_]{1,16}", "liked");
        ensuref(seen_q.insert(s).second, "duplicate song in liked list");
    }
    inf.readEoln();
    inf.readEof();
    return 0;
}
