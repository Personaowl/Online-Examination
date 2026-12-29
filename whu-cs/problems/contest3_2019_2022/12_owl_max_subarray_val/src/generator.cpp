#include "testlib.h"
#include <iostream>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);
    int n = atoi(argv[1]);
    int vmax = atoi(argv[2]);
    string mode = argv[3];
    cout << n << '\n';
    for (int i = 0; i < n; i++) {
        if (i) cout << ' ';
        int v;
        if (mode == "all_neg") v = rnd.next(-vmax, -1);
        else if (mode == "all_pos") v = vmax;
        else if (mode == "min_ext") v = -vmax;
        else if (mode == "alternating") v = (i % 2 == 0) ? vmax : -vmax + 1;
        else v = rnd.next(-vmax, vmax);
        cout << v;
    }
    cout << '\n';
    return 0;
}
