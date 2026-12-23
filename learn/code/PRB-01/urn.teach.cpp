// Input: r b. Two players draw in turn without replacement; the first red wins. Output: chance the first player wins.
#include <bits/stdc++.h>
using namespace std;
string fraction(long long p, long long q) { long long g = gcd(p, q); return to_string(p / g) + "/" + to_string(q / g); }
// [region solve]
string firstPlayerWins(int r, int b) {
    // walk down the tree: at depth d, d blue balls are gone and nobody has won yet
    long long total = 1;                               // C(r + b, r): placements of the red balls
    for (int i = 1; i <= r; ++i) total = total * (b + i) / i;
    long long good = 0;
    for (int first = 0; first <= b; first += 2) {      // the first red is at an even position (0-based)
        int after = r + b - first - 1;                 // positions after it
        long long ways = 1;                            // C(after, r - 1)
        for (int i = 1; i <= r - 1; ++i) ways = ways * (after - (r - 1) + i) / i;
        good += ways;
    }
    return fraction(good, total);
}
// [endregion]
int main() {
    int r, b;
    cin >> r >> b;
    cout << firstPlayerWins(r, b) << "\n";
}
