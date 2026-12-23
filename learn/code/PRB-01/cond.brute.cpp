#include <bits/stdc++.h>
using namespace std;
string fraction(long long p, long long q) { long long g = gcd(p, q); return to_string(p / g) + "/" + to_string(q / g); }
int n, s; long long given = 0, both = 0;
void roll(int d, int sum, bool six) {
    if (d == n) { given += six; both += six && sum >= s; return; }
    for (int f = 1; f <= 6; ++f) roll(d + 1, sum + f, six || f == 6);
}
int main() {
    cin >> n >> s;
    roll(0, 0, false);
    cout << fraction(both, given) << "\n";
}
