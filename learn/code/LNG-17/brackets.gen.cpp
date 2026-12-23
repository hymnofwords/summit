#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? stoull(argv[1]) : 42u);
    auto R = [&](long long a, long long b) { return uniform_int_distribution<long long>(a, b)(rng); };
    int t = (int)R(1, 4);
    const string open = "([{", close = ")]}";
    while (t--) {
        string s;
        if (R(0, 1)) {                              // a correct sequence, maybe damaged afterwards
            vector<char> st;
            int len = (int)R(1, 6);
            for (int i = 0; i < len; ++i) {
                if (!st.empty() && R(0, 1)) { s += close[open.find(st.back())]; st.pop_back(); }
                else { char c = open[R(0, 2)]; st.push_back(c); s += c; }
            }
            while (!st.empty()) { s += close[open.find(st.back())]; st.pop_back(); }
            if (R(0, 2) == 0) s[R(0, (long long)s.size() - 1)] = (open + close)[R(0, 5)];
        } else {
            int len = (int)R(1, 8);
            for (int i = 0; i < len; ++i) s += (open + close)[R(0, 5)];
        }
        cout << s << "\n";
    }
}
