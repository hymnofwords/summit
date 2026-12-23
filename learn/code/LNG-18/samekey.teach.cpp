// samekey: n numbers a_1..a_n. Count pairs i < j with a_i - i == a_j - j. (1-based positions.)
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region solve]
struct SplitMix {                              // a hash that a hacker cannot aim at, because the start value is chosen at run time
    static unsigned long long mix(unsigned long long x) {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }
    size_t operator()(unsigned long long x) const {
        static const unsigned long long start = chrono::steady_clock::now().time_since_epoch().count();
        return (size_t)mix(x + start);
    }
};

ll equalKeyPairs(const vector<int>& a) {
    unordered_map<ll, int, SplitMix> seen;
    seen.reserve(a.size() * 2);                // fewer rehashes
    ll pairs = 0;
    for (int i = 0; i < (int)a.size(); ++i) {
        ll key = (ll)a[i] - (i + 1);
        pairs += seen[key];                    // earlier positions with the same key
        ++seen[key];
    }
    return pairs;
}
// [endregion]

int main() {
    int n;
    scanf("%d", &n);
    vector<int> a(n);
    for (int& x : a) scanf("%d", &x);
    printf("%lld\n", equalKeyPairs(a));
}
