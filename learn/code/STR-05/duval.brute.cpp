#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    string s;
    cin >> s;
    size_t i = 0;
    while (i < s.size()) {
        size_t best = 1;
        for (size_t len = 1; i + len <= s.size(); ++len) {
            string w = s.substr(i, len);
            bool lyn = true;
            for (size_t k = 1; k < len; ++k) lyn &= w < w.substr(k);
            if (lyn) best = len;
        }
        cout << s.substr(i, best) << " ";
        i += best;
    }
    cout << "\n";
}
