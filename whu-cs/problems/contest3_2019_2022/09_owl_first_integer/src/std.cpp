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
        size_t n = line.size(), i = 0;
        while (i < n && !isdigit((unsigned char)line[i])) i++;
        if (i == n) {
            cout << "0\n";
            continue;
        }
        size_t j = i;
        while (j < n && isdigit((unsigned char)line[j])) j++;
        while (i + 1 < j && line[i] == '0') i++;
        cout << line.substr(i, j - i) << '\n';
    }
    return 0;
}
