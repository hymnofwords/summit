#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 9176 + 3);
    int n = 1 + rng() % 14;
    string s;
    if (rng() % 2) {                                    // grow a balanced string, then maybe damage it
        vector<char> w;
        for (int i = 0; i < n; ++i) {
            if (!w.empty() && rng() % 2) { s += (w.back() == '(' ? ')' : w.back() == '[' ? ']' : '}'); w.pop_back(); }
            else { char c = "([{"[rng() % 3]; w.push_back(c); s += c; }
        }
        while (!w.empty()) { s += (w.back() == '(' ? ')' : w.back() == '[' ? ']' : '}'); w.pop_back(); }
        if (rng() % 3 == 0) s[rng() % s.size()] = "()[]{}"[rng() % 6];
    } else {
        for (int i = 0; i < n; ++i) s += "()[]{}"[rng() % 6];
    }
    printf("%s\n", s.c_str());
}
