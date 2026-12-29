#include <iostream>
#include <string>
using namespace std;

static bool is_stop(const string& s, size_t pos) {
    if (s[pos] != 'T') return false;
    return (s[pos + 1] == 'A' && (s[pos + 2] == 'G' || s[pos + 2] == 'A'))
        || (s[pos + 1] == 'G' && s[pos + 2] == 'A');
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        string s;
        cin >> s;
        size_t n = s.size();
        bool ok = (n >= 6 && n % 3 == 0
                   && s[0] == 'A' && s[1] == 'T' && s[2] == 'G'
                   && is_stop(s, n - 3));
        if (ok) {
            for (size_t i = 3; i + 3 < n; i += 3) {
                if (is_stop(s, i)) {
                    ok = false;
                    break;
                }
            }
        }
        cout << (ok ? "YES\n" : "NO\n");
    }
    return 0;
}
