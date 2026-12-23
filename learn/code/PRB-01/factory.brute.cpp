#include <bits/stdc++.h>
using namespace std;
string fraction(long long p, long long q) { long long g = gcd(p, q); return to_string(p / g) + "/" + to_string(q / g); }
int main() {
    int k, j;
    cin >> k >> j;
    long long items = 0, bad = 0, mine = 0;            // list every item one by one
    for (int i = 1; i <= k; ++i) {
        int w, d;
        cin >> w >> d;
        for (int u = 0; u < w * 100; ++u) {
            bool defect = u % 100 < d;
            ++items; bad += defect; mine += defect && i == j;
        }
    }
    cout << fraction(bad, items) << " " << (bad ? fraction(mine, bad) : "-1") << "\n";
}
