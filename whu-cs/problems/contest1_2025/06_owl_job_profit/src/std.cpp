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

    vector<int> ends(n + 1, -1);
    vector<long long> dp(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        ends[i] = jobs[i - 1].y;
        int p = static_cast<int>(
            upper_bound(ends.begin() + 1, ends.begin() + i, jobs[i - 1].x) - ends.begin() - 1
        );
        dp[i] = max(dp[i - 1], dp[p] + jobs[i - 1].z);
    }

    cout << dp[n] << '\n';
    return 0;
}
