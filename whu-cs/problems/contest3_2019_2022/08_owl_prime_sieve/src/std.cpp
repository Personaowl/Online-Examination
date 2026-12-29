#include <cstdio>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    vector<unsigned char> is_comp(n + 1, 0);
    for (int i = 2; 1LL * i * i <= n; i++) {
        if (!is_comp[i]) {
            for (int j = i * i; j <= n; j += i) is_comp[j] = 1;
        }
    }
    string out;
    out.reserve(n);
    bool first = true;
    for (int i = 2; i <= n; i++) {
        if (!is_comp[i]) {
            if (!first) out.push_back(' ');
            out += to_string(i);
            first = false;
        }
    }
    out.push_back('\n');
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
