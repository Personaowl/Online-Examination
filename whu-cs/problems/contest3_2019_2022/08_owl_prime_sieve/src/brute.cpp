#include <iostream>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    bool first = true;
    for (int x = 2; x <= n; x++) {
        bool prime = true;
        for (int d = 2; d < x; d++) {
            if (x % d == 0) { prime = false; break; }
        }
        if (prime) {
            if (!first) cout << ' ';
            cout << x;
            first = false;
        }
    }
    cout << '\n';
    return 0;
}
