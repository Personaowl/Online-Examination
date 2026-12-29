#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    vector<vector<string>> cust(n);
    for (int i = 0; i < n; i++) {
        int k;
        cin >> k;
        cust[i].resize(k);
        for (int j = 0; j < k; j++) cin >> cust[i][j];
    }
    int q;
    cin >> q;
    vector<string> liked(q);
    for (int i = 0; i < q; i++) cin >> liked[i];

    int best_idx = -1, best_cnt = 0;
    for (int i = 0; i < n; i++) {
        int cnt = 0;
        for (const string& s : cust[i]) {
            for (const string& t : liked) {
                if (s == t) { cnt++; break; }
            }
        }
        if (cnt > best_cnt) {
            best_cnt = cnt;
            best_idx = i;
        }
    }
    if (best_idx == -1) {
        cout << "NONE\n";
        return 0;
    }
    vector<string> rec;
    for (const string& s : cust[best_idx]) {
        bool has = false;
        for (const string& t : liked) {
            if (s == t) { has = true; break; }
        }
        if (!has) rec.push_back(s);
    }
    if (rec.empty()) cout << "NONE\n";
    else {
        for (size_t i = 0; i < rec.size(); i++) {
            if (i) cout << ' ';
            cout << rec[i];
        }
        cout << '\n';
    }
    return 0;
}
