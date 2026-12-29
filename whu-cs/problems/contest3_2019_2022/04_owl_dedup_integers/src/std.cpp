#include <iostream>
#include <unordered_set>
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
        unordered_set<int> seen;
        seen.reserve(n * 2 + 16);
        bool first = true;
        for (int i = 0; i < n; i++) {
            int x;
            cin >> x;
            if (seen.insert(x).second) {
                if (!first) cout << ' ';
                cout << x;
                first = false;
            }
        }
        cout << '\n';
    }
    return 0;
}
