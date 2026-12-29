#include <iostream>
#include <string>
using namespace std;

static bool is_stop3(const string& c) {
    return c == "TAG" || c == "TAA" || c == "TGA";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        string s;
        cin >> s;
        if (s.size() < 6 || s.size() % 3 != 0 || s.substr(0, 3) != "ATG") {
            cout << "NO\n";
            continue;
        }
        // Intentionally O(|S|^2) repeated prefix stripping
        s = s.substr(3);
        bool ok = true;
        while (s.size() > 3) {
            if (is_stop3(s.substr(0, 3))) {
                ok = false;
                break;
            }
            s = s.substr(3);
        }
        if (ok && !is_stop3(s)) ok = false;
        cout << (ok ? "YES\n" : "NO\n");
    }
    return 0;
}
