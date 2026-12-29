#include <cstdint>
#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int l, r;
    if (!(cin >> l >> r)) return 0;

    vector<uint8_t> is_comp(r + 1, 0);
    if (r >= 0) is_comp[0] = 1;
    if (r >= 1) is_comp[1] = 1;
    for (int i = 2; 1LL * i * i <= r; ++i) {
        if (!is_comp[i]) {
            for (int j = i * i; j <= r; j += i) {
                is_comp[j] = 1;
            }
        }
    }

    int prev_p = -1;
    int best_p = -1, best_q = -1;
    int best_diff = r + 1;
    for (int x = max(2, l); x <= r; ++x) {
        if (!is_comp[x]) {
            if (prev_p != -1 && x - prev_p < best_diff) {
                best_diff = x - prev_p;
                best_p = prev_p;
                best_q = x;
                if (best_diff == 1) break;
            }
            prev_p = x;
        }
    }
    cout << best_p << ' ' << best_q << '\n';
    return 0;
}
