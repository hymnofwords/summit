// Exactly K neighbour swaps, teaching version.
// Input: n and K, then a permutation of 1..n. One move swaps two neighbouring numbers. Output YES if the numbers
// can be put in increasing order using exactly K moves (no more, no fewer), otherwise NO.
#include <iostream>
#include <vector>
using namespace std;
// [region solve]
bool sortableInExactly(const vector<int>& p, long long k) {
    long long inversions = 0;                                // pairs that stand in the wrong order
    for (size_t i = 0; i < p.size(); ++i)
        for (size_t j = i + 1; j < p.size(); ++j) inversions += p[i] > p[j];
    if (k < inversions) return false;                        // each move fixes at most one pair
    if ((k - inversions) % 2 != 0) return false;             // each move changes the parity of the pair count
    if (k == inversions) return true;
    return p.size() >= 2;                                    // spare moves are wasted in pairs: swap, swap back
}
// [endregion]

int main() {
    int n;
    long long k;
    cin >> n >> k;
    vector<int> p(n);
    for (auto& x : p) cin >> x;
    cout << (sortableInExactly(p, k) ? "YES" : "NO") << "\n";
}
