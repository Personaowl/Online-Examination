#include "testlib.h"
#include <iostream>
#include <string>
using namespace std;

static const string NON_DIGITS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ+-*/[]()_!@#.,:;?";

string rand_non_digits(int len) {
    string s(len, 'a');
    for (int i = 0; i < len; i++) {
        // Allow single interior spaces (never leading, trailing, or consecutive)
        if (i > 0 && i + 1 < len && s[i - 1] != ' ' && rnd.next(0, 9) == 0) {
            s[i] = ' ';
        } else {
            s[i] = NON_DIGITS[rnd.next(0, (int)NON_DIGITS.size() - 1)];
        }
    }
    return s;
}

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);
    int T = atoi(argv[1]);
    int L = atoi(argv[2]);
    string mode = argv[3];
    cout << T << '\n';
    if (mode == "sub1_basic") {
        cout << "owl -004209abc999\n";
    } else if (mode == "sub1_zeros") {
        cout << "###000000xyz123\n";
    } else if (mode == "sub1_none") {
        cout << "Hello Owl! No numbers here: ---+++\n";
    } else if (mode == "sub1_max") {
        cout << rand_non_digits(40) << "1000000000" << rand_non_digits(50) << "\n";
    } else if (mode == "long_prefix") {
        // 199990 non-digits + 10 digits -> kills O(|S|^2) front erase
        cout << rand_non_digits(L - 10) << "0001234567\n";
    } else if (mode == "long_zeros_big") {
        // huge leading zeros + 50-digit big integer
        string s(L - 60, '0');
        string big(50, '9');
        for (int i = 0; i < 50; i++) big[i] = char('0' + rnd.next(1, 9));
        cout << "owl:" << s << big << "tail!\n";
    } else if (mode == "all_digits_max") {
        string s(L, '0');
        s[0] = '9';
        for (int i = 1; i < L; i++) s[i] = char('0' + rnd.next(0, 9));
        cout << s << '\n';
    } else if (mode == "all_zeros") {
        cout << string(L, '0') << '\n';
    } else {
        int per = L / T;
        for (int t = 0; t < T; t++) {
            int kind = t % 5;
            if (kind == 0) cout << rand_non_digits(per) << '\n';
            else if (kind == 1) cout << "a" << string(max(1, per - 2), '0') << "5\n";
            else if (kind == 2) cout << string(per, '0') << '\n';
            else if (kind == 3) {
                string d(max(1, per - 10), '1');
                for (char& c : d) c = char('0' + rnd.next(0, 9));
                cout << "log -+" << d << "end!\n";
            } else {
                cout << rand_non_digits(max(1, per / 2)) << rnd.next(0, 999999999) << rand_non_digits(max(1, per / 3)) << '\n';
            }
        }
    }
    return 0;
}
