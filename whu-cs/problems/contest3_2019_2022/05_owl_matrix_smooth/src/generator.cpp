#include "testlib.h"
#include <iostream>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);
    int n = atoi(argv[1]);
    int m = atoi(argv[2]);
    int vmax = atoi(argv[3]);
    string mode = argv[4];
    cout << n << ' ' << m << '\n';
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (j) cout << ' ';
            int v;
            if (mode == "zero") v = 0;
            else if (mode == "max") v = vmax;
            else if (mode == "checker") v = ((i + j) % 2 == 0) ? 0 : vmax;
            else v = rnd.next(0, vmax);
            cout << v;
        }
        cout << '\n';
    }
    return 0;
}
