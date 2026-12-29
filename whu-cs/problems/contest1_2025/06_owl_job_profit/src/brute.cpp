#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

struct Job {
    int x, y;
    long long z;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;
    vector<Job> jobs(n);
    for (int i = 0; i < n; ++i) {
        cin >> jobs[i].x >> jobs[i].y >> jobs[i].z;
    }

    sort(jobs.begin(), jobs.end(), [](const Job& a, const Job& b) {
        if (a.y != b.y) return a.y < b.y;
        return a.x < b.x;
    });

    // O(n^2) DP (passes Subtask 1 & 2, TLEs on Subtask 3).
    vector<long long> dp(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        long long best = dp[i - 1];
        int p = 0;
        for (int j = i - 1; j >= 1; --j) {
            if (jobs[j - 1].y <= jobs[i - 1].x) {
                p = j;
                break;
            }
        }
        best = max(best, dp[p] + jobs[i - 1].z);
        dp[i] = best;
    }

    cout << dp[n] << '\n';
    return 0;
}
