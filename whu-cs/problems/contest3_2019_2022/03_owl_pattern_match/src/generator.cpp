#include "testlib.h"
#include <iostream>
#include <string>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);
    int n = atoi(argv[1]);
    int m = atoi(argv[2]);
    string mode = argv[3];
    string s, p;
    if (mode == "anti_naive") {
        s.assign(n, 'a');
        p.assign(m, 'a');
        p[m - 1] = 'b';
    } else if (mode == "all_a") {
        s.assign(n, 'a');
        p.assign(m, 'a');
    } else if (mode == "periodic") {
        string unit = "abacaba";
        for (int i = 0; i < n; i++) s.push_back(unit[i % unit.size()]);
        for (int i = 0; i < m; i++) p.push_back(unit[i % unit.size()]);
    } else if (mode == "p_longer") {
        s.assign(n, 'a');
        p.assign(m, 'a');
    } else {
        int alpha = (mode == "binary") ? 2 : 26;
        s.resize(n);
        p.resize(m);
        for (int i = 0; i < n; i++) s[i] = char('a' + rnd.next(0, alpha - 1));
        if (m <= n && rnd.next(0, 1)) {
            int pos = rnd.next(0, n - m);
            p = s.substr(pos, m);
        } else {
            for (int i = 0; i < m; i++) p[i] = char('a' + rnd.next(0, alpha - 1));
        }
    }
    cout << s << '\n' << p << '\n';
    return 0;
}
