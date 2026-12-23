// Painting a fence, teaching version.
// Input: n and k. A fence has n posts in a row and k colours are available. Count the ways to paint every post so that
// no three neighbouring posts have the same colour. Output the count modulo 1000000007.
#include <iostream>
using namespace std;
const long long MOD = 1000000007;
// [region solve]
long long countFences(long long n, long long k) {
    if (n == 1) return k % MOD;
    // sameAsBefore = ways in which the last two posts have the same colour; differs = ways in which they differ
    long long sameAsBefore = k % MOD;                        // two posts: the same colour twice
    long long differs = k * (k - 1) % MOD;                   // two posts: two different colours
    for (long long post = 3; post <= n; ++post) {
        long long nextSame = differs;                        // copying the colour is allowed only after a change
        long long nextDiffers = (sameAsBefore + differs) % MOD * ((k - 1) % MOD) % MOD;   // any change is allowed
        sameAsBefore = nextSame;
        differs = nextDiffers;
    }
    return (sameAsBefore + differs) % MOD;
}
// [endregion]

int main() {
    long long n, k;
    cin >> n >> k;
    cout << countFences(n, k) << "\n";
}
