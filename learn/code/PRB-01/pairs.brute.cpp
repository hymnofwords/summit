#include <bits/stdc++.h>
using namespace std;
string fraction(long long p, long long q) { long long g = gcd(p, q); return to_string(p / g) + "/" + to_string(q / g); }
int main() {
    string w;
    cin >> w;
    int n = w.size();
    vector<int> p(n);
    iota(p.begin(), p.end(), 0);
    long long total = 0, ways = 0;
    do {
        ++ways;
        for (int i = 0; i + 1 < n; ++i) total += w[p[i]] == w[p[i + 1]];
    } while (next_permutation(p.begin(), p.end()));
    cout << fraction(total, ways) << "\n";
}
