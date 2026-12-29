#include <iostream>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    // Exhaustive enumeration over (c25, c10, c5) combinations without greedy assumption: O(n^3 / 1250)
    int best_tot = n + 1;
    int b25 = 0, b10 = 0, b5 = 0, b1 = n;
    for (int c25 = 0; c25 * 25 <= n; c25++) {
        int rem1 = n - c25 * 25;
        for (int c10 = 0; c10 * 10 <= rem1; c10++) {
            int rem2 = rem1 - c10 * 10;
            for (int c5 = 0; c5 * 5 <= rem2; c5++) {
                int c1 = rem2 - c5 * 5;
                int tot = c25 + c10 + c5 + c1;
                if (tot < best_tot) {
                    best_tot = tot;
                    b25 = c25; b10 = c10; b5 = c5; b1 = c1;
                }
            }
        }
    }
    bool first = true;
    auto emit = [&](int val, int cnt) {
        for (int i = 0; i < cnt; i++) {
            if (!first) cout << ' ';
            cout << val;
            first = false;
        }
    };
    emit(25, b25); emit(10, b10); emit(5, b5); emit(1, b1);
    cout << '\n';
    return 0;
}
