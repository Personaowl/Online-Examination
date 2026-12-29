#include "testlib.h"
#include <iostream>
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);
    int T = atoi(argv[1]);
    int n_each = atoi(argv[2]);
    string mode = argv[3];
    cout << T << '\n';
    for (int t = 0; t < T; t++) {
        int n = n_each;
        cout << n << '\n';
        for (int i = 0; i < n; i++) {
            if (i) cout << ' ';
            int v;
            if (mode == "all_distinct") {
                v = -1000000000 + i * 7 + t * 13;
                if (i == n - 1 && t == T - 1) v = 1000000000;
            } else if (mode == "all_same") {
                v = (t % 2 == 0) ? -1000000000 : 1000000000;
            } else if (mode == "small_val") {
                v = rnd.next(-50, 50);
            } else {
                v = rnd.next(-1000000000, 1000000000);
            }
            cout << v;
        }
        cout << '\n';
    }
    return 0;
}
