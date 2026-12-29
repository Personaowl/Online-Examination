#include <iostream>
#include <string>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    if (!(cin >> s)) return 0;

    // 0: East, 1: North, 2: West, 3: South
    const int dx[4] = {1, 0, -1, 0};
    const int dy[4] = {0, 1, 0, -1};
    int dir = 0;
    long long x = 0, y = 0;
    for (char ch : s) {
        if (ch == '.') {
            x += dx[dir];
            y += dy[dir];
        } else if (ch == '<') {
            dir = (dir + 1) & 3;
        } else if (ch == '>') {
            dir = (dir + 3) & 3;
        }
    }
    cout << '(' << x << ',' << y << ")\n";
    return 0;
}
