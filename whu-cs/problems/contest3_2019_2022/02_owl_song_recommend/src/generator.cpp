#include "testlib.h"
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);
    int n = atoi(argv[1]);
    int total_k = atoi(argv[2]);
    int q = atoi(argv[3]);
    int pool_sz = atoi(argv[4]);
    string mode = argv[5];

    vector<string> pool(pool_sz);
    for (int i = 0; i < pool_sz; i++) {
        pool[i] = "song_" + to_string(i + 1);
    }

    cout << n << "\n";
    vector<int> ks(n, 1);
    int rem = total_k - n;
    for (int i = 0; i < n; i++) {
        int add = (i == n - 1) ? rem : rnd.next(0, min(rem, max(0, 2 * rem / (n - i))));
        add = min(add, pool_sz - 1);
        ks[i] += add;
        rem -= add;
    }

    for (int i = 0; i < n; i++) {
        int k = min(ks[i], pool_sz);
        vector<int> ids;
        if (mode == "no_overlap") {
            int lim = max(k, pool_sz / 2);
            vector<int> avail;
            for (int x = 0; x < lim; x++) avail.push_back(x);
            shuffle(avail.begin(), avail.end());
            ids.assign(avail.begin(), avail.begin() + k);
        } else if (mode == "all_subset" && i == 0) {
            k = min(k, q);
            for (int x = 0; x < k; x++) ids.push_back(x);
        } else {
            // sample k distinct from [0, pool_sz)
            if (k * 2 >= pool_sz) {
                vector<int> p(pool_sz);
                for (int x = 0; x < pool_sz; x++) p[x] = x;
                shuffle(p.begin(), p.end());
                ids.assign(p.begin(), p.begin() + k);
            } else {
                vector<int> used;
                // fast unique sampling using set-like check via hash? use rnd.distinct
                ids = rnd.distinct(k, 0, pool_sz - 1);
                shuffle(ids.begin(), ids.end());
            }
        }
        cout << ids.size();
        for (int id : ids) cout << ' ' << pool[id];
        cout << '\n';
    }

    vector<int> qids;
    if (mode == "no_overlap") {
        int start = pool_sz / 2;
        q = min(q, pool_sz - start);
        qids = rnd.distinct(q, start, pool_sz - 1);
    } else if (mode == "all_subset") {
        for (int x = 0; x < q; x++) qids.push_back(x);
    } else {
        qids = rnd.distinct(q, 0, pool_sz - 1);
    }
    shuffle(qids.begin(), qids.end());
    cout << qids.size();
    for (int id : qids) cout << ' ' << pool[id];
    cout << '\n';
    return 0;
}
