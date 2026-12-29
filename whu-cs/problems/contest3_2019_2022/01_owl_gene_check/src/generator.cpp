#include "testlib.h"
#include <iostream>
#include <string>
#include <vector>
using namespace std;

static const char BASES[4] = {'A', 'C', 'G', 'T'};
static const string STOPS[3] = {"TAG", "TAA", "TGA"};

string rand_nonstop_codon() {
    while (true) {
        string c(3, 'A');
        for (int i = 0; i < 3; i++) c[i] = BASES[rnd.next(0, 3)];
        if (c != "TAG" && c != "TAA" && c != "TGA") return c;
    }
}

string make_valid(int codons) {
    string s = "ATG";
    for (int i = 0; i < codons - 2; i++) s += rand_nonstop_codon();
    s += STOPS[rnd.next(0, 2)];
    return s;
}

string make_case(int max_len, int mode) {
    if (mode == 0) {
        int c = max(2, max_len / 3);
        return make_valid(c);
    } else if (mode == 1) {
        // valid except internal stop codon near the end
        int c = max(3, max_len / 3);
        string s = make_valid(c);
        int pos = (c - 2) * 3;
        string st = STOPS[rnd.next(0, 2)];
        s[pos] = st[0]; s[pos + 1] = st[1]; s[pos + 2] = st[2];
        return s;
    } else if (mode == 2) {
        // unaligned stop inside (e.g. offset +1 or +2) -> STILL VALID!
        int c = max(4, max_len / 3);
        string s = "ATG";
        for (int i = 0; i < c - 2; i++) {
            if (i % 2 == 0) s += "CTA";
            else s += "GCT"; // contains TAG across boundary!
        }
        s += STOPS[rnd.next(0, 2)];
        return s;
    } else if (mode == 3) {
        // length not divisible by 3 or too short
        int len = rnd.next(1, min(max_len, 20));
        string s(len, 'A');
        for (int i = 0; i < len; i++) s[i] = BASES[rnd.next(0, 3)];
        return s;
    } else {
        // wrong start or wrong end
        int c = max(2, max_len / 3);
        string s = make_valid(c);
        if (rnd.next(0, 1)) s[0] = 'C';
        else s[s.size() - 1] = 'C';
        return s;
    }
}

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);
    int T = atoi(argv[1]);
    int max_len = atoi(argv[2]);
    string kind = argv[3];
    cout << T << "\n";
    if (kind == "single_valid") {
        cout << make_valid(max_len / 3) << "\n";
    } else if (kind == "single_bad_stop") {
        cout << make_case(max_len, 1) << "\n";
    } else if (kind == "single_unaligned") {
        cout << make_case(max_len, 2) << "\n";
    } else if (kind == "single_edge") {
        cout << "ATGTAG\n";
    } else if (kind == "long_valid") {
        cout << make_valid(max_len / 3) << "\n";
    } else if (kind == "long_late_stop") {
        cout << make_case(max_len, 1) << "\n";
    } else if (kind == "many_max_T") {
        // T = 10000, total <= 300000
        for (int i = 0; i < T; i++) {
            int l = rnd.next(1, 27);
            if (i == 0) cout << "A\n";
            else if (i == 1) cout << "ATG\n";
            else if (i == 2) cout << "ATGTAA\n";
            else if (i == 3) cout << "ATGTGA\n";
            else cout << make_case(max(6, l), i % 5) << "\n";
        }
    } else {
        int budget = 300000;
        for (int i = 0; i < T; i++) {
            int rem = T - i;
            int cap = min(max_len, budget - (rem - 1));
            int l = rnd.next(1, max(1, cap));
            string s = make_case(l, rnd.next(0, 4));
            if ((int)s.size() > cap) s.resize(cap);
            budget -= (int)s.size();
            cout << s << "\n";
        }
    }
    return 0;
}
