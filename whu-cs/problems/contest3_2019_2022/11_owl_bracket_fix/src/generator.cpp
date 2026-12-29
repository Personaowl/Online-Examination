#include "testlib.h"
#include <iostream>
#include <string>
#include <vector>
using namespace std;

static const char ALL[6] = {'(', ')', '[', ']', '{', '}'};
static const char OP[3] = {'(', '[', '{'};
static const char CL[3] = {')', ']', '}'};

string make_valid(int len) {
    len -= len % 2;
    string s;
    s.reserve(len);
    vector<int> st;
    int half = len / 2;
    int opened = 0;
    for (int i = 0; i < len; i++) {
        bool can_open = (opened < half);
        bool can_close = !st.empty();
        if (can_open && (!can_close || rnd.next(0, 1))) {
            int t = rnd.next(0, 2);
            s.push_back(OP[t]);
            st.push_back(t);
            opened++;
        } else {
            s.push_back(CL[st.back()]);
            st.pop_back();
        }
    }
    return s;
}

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);
    int n = atoi(argv[1]);
    string mode = argv[2];
    string s;
    if (mode == "single") {
        s = "(";
    } else if (mode == "valid") {
        s = make_valid(n);
    } else if (mode == "empty_all") {
        // guaranteed EMPTY: all closing then all opening
        int a = n / 2;
        for (int i = 0; i < a; i++) s.push_back(CL[rnd.next(0, 2)]);
        for (int i = a; i < n; i++) s.push_back(OP[rnd.next(0, 2)]);
    } else if (mode == "anti_n2") {
        // n/2 '(' followed by n/2 ']' -> every ']' scans full stack in O(n^2) brute!
        int a = n / 2;
        s.assign(a, '(');
        s.append(n - a, ']');
    } else if (mode == "anti_n2_valid_tail") {
        int a = n / 2 - 1;
        s.push_back('[');
        s.append(a, '(');
        s.append(a, '}');
        s.push_back(']');
    } else {
        s.resize(n);
        for (int i = 0; i < n; i++) s[i] = ALL[rnd.next(0, 5)];
    }
    cout << s << '\n';
    return 0;
}
