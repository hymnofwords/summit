#include <bits/stdc++.h>
using namespace std;
string fraction(long long p, long long q) { long long g = gcd(p, q); return to_string(p / g) + "/" + to_string(q / g); }
int main() {
    string w;
    cin >> w;
    // [region snippet]
    long long seen[26] = {}, sum = 0;
    for (char c : w) sum += 2 * seen[c - 'A']++;       // every ordered pair of equal letters
    // [endregion]
    cout << fraction(sum, w.size()) << "\n";
}
