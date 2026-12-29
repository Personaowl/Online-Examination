#include <iostream>

using namespace std;

bool is_prime(int x) {
    if (x < 2) return false;
    for (int i = 2; 1LL * i * i <= x; ++i) {
        if (x % i == 0) return false;
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int l, r;
    if (!(cin >> l >> r)) return 0;

    int prev_p = -1;
    int best_p = -1, best_q = -1;
    int best_diff = r + 1;
    for (int x = max(2, l); x <= r; ++x) {
        if (is_prime(x)) {
            if (prev_p != -1 && x - prev_p < best_diff) {
                best_diff = x - prev_p;
                best_p = prev_p;
                best_q = x;
            }
            prev_p = x;
        }
    }
    cout << best_p << ' ' << best_q << '\n';
    return 0;
}
