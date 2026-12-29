#include "testlib.h"
#include <iostream>
#include <set>
#include <utility>
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);
    int n = atoi(argv[1]);
    int dmax = atoi(argv[2]);
    int smax = atoi(argv[3]);
    string mode = argv[4];
    cout << n << '\n';
    if (mode == "same_day") {
        // all on day 1, distinct scores 1..n (and max)
        for (int i = 0; i < n; i++) {
            int s = (i == n - 1) ? smax : (i + 1);
            cout << 1 << ' ' << s << '\n';
        }
    } else if (mode == "all_diff_days") {
        vector<int> mid = rnd.distinct(max(0, n - 2), 2, dmax - 1);
        for (int i = 0; i < n; i++) {
            int d = (i == 0) ? 1 : ((i == n - 1) ? dmax : mid[i - 1]);
            int s = (i == 0) ? 1 : ((i == n - 1) ? smax : rnd.next(1, smax));
            cout << d << ' ' << s << '\n';
        }
    } else {
        int distinct_days = (mode == "dense_days") ? max(1, n / 10) : max(1, n / 2);
        vector<int> day_pool = rnd.distinct(min(distinct_days, dmax), 1, dmax);
        set<pair<int, int>> used;
        for (int i = 0; i < n; i++) {
            int d, s;
            do {
                d = day_pool[rnd.next(0, (int)day_pool.size() - 1)];
                s = rnd.next(1, smax);
            } while (!used.insert({d, s}).second);
            cout << d << ' ' << s << '\n';
        }
    }
    return 0;
}
