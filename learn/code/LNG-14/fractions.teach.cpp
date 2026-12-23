#include <bits/stdc++.h>
using namespace std;

struct Fraction {
    long long num, den;
    Fraction(long long n, long long d) : num(d < 0 ? -n : n), den(d < 0 ? -d : d) {}
    bool operator<(const Fraction& o) const { return num * o.den < o.num * den; }
};

int main() {
    int n;
    cin >> n;
    vector<Fraction> f;
    while (n--) { long long a, b; cin >> a >> b; f.push_back(Fraction(a, b)); }
    Fraction best = f[0];
    int at = 0;
    for (int i = 1; i < (int)f.size(); ++i) if (f[i] < best) { best = f[i]; at = i; }
    cout << at + 1 << "\n";
}
