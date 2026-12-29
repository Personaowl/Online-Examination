#include <iostream>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    const int coins[4] = {25, 10, 5, 1};
    bool first = true;
    for (int c : coins) {
        while (n >= c) {
            if (!first) cout << ' ';
            cout << c;
            first = false;
            n -= c;
        }
    }
    cout << '\n';
    return 0;
}
