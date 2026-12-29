#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n;
        cin >> n;
        vector<int> res;
        for (int i = 0; i < n; i++) {
            int x;
            cin >> x;
            bool dup = false;
            for (int y : res) {
                if (y == x) { dup = true; break; }
            }
            if (!dup) res.push_back(x);
        }
        for (size_t i = 0; i < res.size(); i++) {
            if (i) cout << ' ';
            cout << res[i];
        }
        cout << '\n';
    }
    return 0;
}
