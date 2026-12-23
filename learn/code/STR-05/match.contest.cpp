#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// does the whole text match the pattern? '?' is any one letter, '*' any run; pattern length below 63
bool matches(const string& p, const string& t) {
    int m = p.size();
    auto closure = [&](unsigned long long set) {                 // a star may be skipped without reading
        for (int i = 0; i < m; ++i)
            if (p[i] == '*' && (set >> i & 1)) set |= 1ULL << (i + 1);
        return set;
    };
    unsigned long long now = closure(1);                          // bit i: the first i symbols are used up
    for (char c : t) {
        unsigned long long next = 0;
        for (int i = 0; i < m; ++i) {
            if (!(now >> i & 1)) continue;
            if (p[i] == '*') next |= 1ULL << i;                   // the star swallows c and stays
            else if (p[i] == '?' || p[i] == c) next |= 1ULL << (i + 1);
        }
        now = closure(next);
    }
    return now >> m & 1;
}
// [endregion]
int main() {
    string p, t;
    cin >> p >> t;
    cout << (matches(p, t) ? "YES" : "NO") << "\n";
}
