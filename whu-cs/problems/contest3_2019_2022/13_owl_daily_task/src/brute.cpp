#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    vector<int> d(n), s(n);
    for (int i = 0; i < n; i++) cin >> d[i] >> s[i];
    // O(n^2): for each task i, check if any other task j on same day has higher reward
    vector<int> chosen;
    long long total = 0;
    for (int i = 0; i < n; i++) {
        bool is_best = true;
        for (int j = 0; j < n; j++) {
            if (d[j] == d[i] && s[j] > s[i]) {
                is_best = false;
                break;
            }
        }
        if (is_best) {
            chosen.push_back(i + 1);
            total += s[i];
        }
    }
    for (size_t i = 0; i < chosen.size(); i++) {
        if (i) cout << ' ';
        cout << chosen[i];
    }
    cout << '\n' << total << '\n';
    return 0;
}
