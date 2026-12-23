// Input: a word. Shuffle its letters uniformly. Output: expected number of equal neighbouring pairs, as a fraction.
#include <bits/stdc++.h>
using namespace std;
string fraction(long long p, long long q) { long long g = gcd(p, q); return to_string(p / g) + "/" + to_string(q / g); }
// [region solve]
string expectedPairs(const string& word) {
    long long n = word.size();
    array<long long, 26> count{};
    for (char c : word) ++count[c - 'A'];
    long long sum = 0;
    for (long long c : count) sum += c * (c - 1);
    // each of the n - 1 neighbouring places matches with probability sum / (n (n - 1))
    return fraction(sum, n);
}
// [endregion]
int main() {
    string w;
    cin >> w;
    cout << expectedPairs(w) << "\n";
}
