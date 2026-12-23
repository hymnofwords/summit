#include <bits/stdc++.h>
using namespace std;
string fraction(long long p, long long q) { long long g = gcd(p, q); return to_string(p / g) + "/" + to_string(q / g); }
int n, lo, hi; long long good = 0, all = 0;
void roll(int d, int s) {
    if (d == n) { ++all; good += s >= lo && s <= hi; return; }
    for (int f = 1; f <= 6; ++f) roll(d + 1, s + f);
}
int main() {
    cin >> n >> lo >> hi;
    roll(0, 0);
    cout << fraction(good, all) << "\n";
}
