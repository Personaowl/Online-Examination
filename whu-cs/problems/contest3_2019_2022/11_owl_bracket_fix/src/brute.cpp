#include <iostream>
#include <string>
#include <utility>
#include <vector>
using namespace std;

static char match_open(char c) {
    if (c == ')') return '(';
    if (c == ']') return '[';
    if (c == '}') return '{';
    return 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    if (!(cin >> s)) return 0;
    int n = (int)s.size();
    vector<pair<char, int>> st;
    vector<unsigned char> keep(n, 0);
    int kept = 0;

    // O(n^2) linear scan of stack on each closing bracket
    for (int i = 0; i < n; i++) {
        char c = s[i];
        if (c == '(' || c == '[' || c == '{') {
            st.push_back({c, i});
        } else {
            char need = match_open(c);
            int pos = -1;
            for (int j = (int)st.size() - 1; j >= 0; j--) {
                if (st[j].first == need) { pos = j; break; }
            }
            if (pos != -1) {
                int idx = st[pos].second;
                st.resize(pos);
                keep[idx] = 1;
                keep[i] = 1;
                kept += 2;
            }
        }
    }

    if (kept == n) cout << "VALID\n";
    else if (kept == 0) cout << "EMPTY\n";
    else {
        for (int i = 0; i < n; i++) if (keep[i]) cout << s[i];
        cout << '\n';
    }
    return 0;
}
