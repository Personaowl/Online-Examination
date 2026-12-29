#include <iostream>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    long long best_sum = 0, cur_sum = 0;
    int best_l = 1, best_r = 1, cur_l = 1;

    for (int i = 1; i <= n; ++i) {
        long long x;
        cin >> x;
        if (i == 1) {
            cur_sum = best_sum = x;
            cur_l = best_l = best_r = 1;
        } else {
            if (cur_sum >= 0) {
                cur_sum += x;
            } else {
                cur_sum = x;
                cur_l = i;
            }
            if (cur_sum > best_sum) {
                best_sum = cur_sum;
                best_l = cur_l;
                best_r = i;
            }
        }
    }
    cout << best_l << ' ' << best_r << ' ' << best_sum << '\n';
    return 0;
}
