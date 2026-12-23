#include <bits/stdc++.h>
using namespace std;

int main() {
    string a, b;
    cin >> a >> b;
    auto nth = [](const string& s, int k) {      // k-th number, or -1 when there is none
        int dots = 0, val = -1;
        for (char c : s) {
            if (c == '.') ++dots;
            else if (dots == k) val = max(val, 0) * 10 + (c - '0');
        }
        return val;
    };
    for (int k = 0; k < 30; ++k) {
        int x = nth(a, k), y = nth(b, k);
        if (x != y) { cout << (x < y ? "<" : ">") << "\n"; return 0; }
    }
    cout << "=\n";
}
