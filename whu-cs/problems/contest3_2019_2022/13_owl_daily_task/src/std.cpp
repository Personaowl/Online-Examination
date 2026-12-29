#include <algorithm>
#include <iostream>
#include <unordered_map>
#include <utility>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    unordered_map<int, pair<int, int>> best;
    best.reserve(n * 2 + 16);
    for (int i = 1; i <= n; i++) {
        int d, s;
        cin >> d >> s;
        auto it = best.find(d);
        if (it == best.end() || s > it->second.first) {
            best[d] = {s, i};
        }
    }
    vector<int> ids;
    ids.reserve(best.size());
    long long total = 0;
    for (const auto& kv : best) {
        total += kv.second.first;
        ids.push_back(kv.second.second);
    }
    sort(ids.begin(), ids.end());
    for (size_t i = 0; i < ids.size(); i++) {
        if (i) cout << ' ';
        cout << ids[i];
    }
    cout << '\n' << total << '\n';
    return 0;
}
