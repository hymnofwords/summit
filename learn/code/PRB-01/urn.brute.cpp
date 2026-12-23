#include <bits/stdc++.h>
using namespace std;
string fraction(long long p, long long q) { long long g = gcd(p, q); return to_string(p / g) + "/" + to_string(q / g); }
int main() {
    int r, b;
    cin >> r >> b;
    string s = string(b, 'b') + string(r, 'r');
    long long good = 0, all = 0;
    do { ++all; good += s.find('r') % 2 == 0; } while (next_permutation(s.begin(), s.end()));
    cout << fraction(good, all) << "\n";
}
