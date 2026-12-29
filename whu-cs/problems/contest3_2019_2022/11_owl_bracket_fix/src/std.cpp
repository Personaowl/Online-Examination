#include <iostream>
#include <string>
#include <utility>
#include <vector>
using namespace std;

static int open_id(char c) {
    if (c == '(') return 0;
    if (c == '[') return 1;
    if (c == '{') return 2;
    return -1;
}

static int close_id(char c) {
    if (c == ')') return 0;
    if (c == ']') return 1;
    if (c == '}') return 2;
    return -1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    if (!(cin >> s)) return 0;
    int n = (int)s.size();
    vector<pair<int, int>> st;
    st.reserve(n);
    int cnt[3] = {0, 0, 0};
    vector<unsigned char> keep(n, 0);
    int kept = 0;

    for (int i = 0; i < n; i++) {
        int oid = open_id(s[i]);
        if (oid != -1) {
            st.push_back({oid, i});
            cnt[oid]++;
        } else {
            int cid = close_id(s[i]);
            if (cnt[cid] > 0) {
                while (!st.empty() && st.back().first != cid) {
                    cnt[st.back().first]--;
                    st.pop_back();
                }
                int idx = st.back().second;
                cnt[cid]--;
                st.pop_back();
                keep[idx] = 1;
                keep[i] = 1;
                kept += 2;
            }
        }
    }

    if (kept == n) {
        cout << "VALID\n";
    } else if (kept == 0) {
        cout << "EMPTY\n";
    } else {
        string res;
        res.reserve(kept);
        for (int i = 0; i < n; i++) {
            if (keep[i]) res.push_back(s[i]);
        }
        cout << res << '\n';
    }
    return 0;
}
