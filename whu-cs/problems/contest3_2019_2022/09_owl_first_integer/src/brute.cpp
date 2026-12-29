#include <cctype>
#include <iostream>
#include <string>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    string line;
    getline(cin, line);
    while (T--) {
        getline(cin, line);
        // Intentionally O(|S|^2) erase from front
        while (!line.empty() && !isdigit((unsigned char)line[0])) {
            line.erase(0, 1);
        }
        if (line.empty()) {
            cout << "0\n";
            continue;
        }
        string num;
        while (!line.empty() && isdigit((unsigned char)line[0])) {
            num.push_back(line[0]);
            line.erase(0, 1);
        }
        while (num.size() > 1 && num[0] == '0') {
            num.erase(0, 1);
        }
        cout << num << '\n';
    }
    return 0;
}
