#include <bits/stdc++.h>
using namespace std;

// Two numbers add up to a multiple of k exactly when their remainders add up to 0 or to k.
// So count how many numbers have each remainder, then pair the remainder r with the remainder k - r.
long long divisiblePairs(const vector<long long>& a, long long k) {
    map<long long, long long> seen;                      // remainder -> how many numbers have it
    long long pairs = 0;
    for (long long x : a) {
        long long r = x % k;
        long long partner = (k - r) % k;                 // the remainder that completes r (0 pairs with 0)
        auto it = seen.find(partner);
        if (it != seen.end()) pairs += it->second;       // every earlier number with that remainder makes a pair
        ++seen[r];
    }
    return pairs;
}

int main() {
    long long n, k;
    cin >> n >> k;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    cout << divisiblePairs(a, k) << "\n";
}
