#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
// Compare a/b with c/d by continued fractions (Euclid), with no wide multiplication.
int cmpFrac(ull a, ull b, ull c, ull d) {
    ull qa = a / b, qc = c / d;
    if (qa != qc) return qa < qc ? -1 : 1;
    ull ra = a % b, rc = c % d;
    if (ra == 0 && rc == 0) return 0;
    if (ra == 0) return -1;
    if (rc == 0) return 1;
    return -cmpFrac(b, ra, d, rc);                       // fractional parts: invert, the order flips
}
string mulStr(ull x, ull y) {                           // schoolbook multiplication on decimal digits
    string X = to_string(x), Y = to_string(y);
    vector<int> r(X.size() + Y.size(), 0);
    for (int i = (int)X.size() - 1; i >= 0; --i)
        for (int j = (int)Y.size() - 1; j >= 0; --j) r[i + j + 1] += (X[i] - '0') * (Y[j] - '0');
    for (int i = (int)r.size() - 1; i > 0; --i) { r[i - 1] += r[i] / 10; r[i] %= 10; }
    string s;
    for (int v : r) s += char('0' + v);
    size_t p = s.find_first_not_of('0');
    return p == string::npos ? "0" : s.substr(p);
}
int main() {
    int q;
    scanf("%d", &q);
    while (q--) {
        ull a, b, c, d;
        scanf("%llu %llu %llu %llu", &a, &b, &c, &d);
        int r = cmpFrac(a, b, c, d);
        printf("%c %s\n", r < 0 ? '<' : r > 0 ? '>' : '=', mulStr(a, c).c_str());
    }
}
