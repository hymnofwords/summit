// Linear sieve. Input: n (1 <= n). Output: number of primes up to n, and the sum of smallest prime factors of 2..n.
#include <iostream>
#include <vector>
using namespace std;
// [region solve]
// spf[v] = smallest prime factor of v. Every composite is written exactly once.
vector<int> linearSieve(int n, vector<int>& primes) {
    vector<int> spf(n + 1, 0);
    for (int i = 2; i <= n; ++i) {
        if (spf[i] == 0) {                 // nobody wrote it: i is prime
            spf[i] = i;
            primes.push_back(i);
        }
        for (int p : primes) {
            if (p > spf[i] || (long long)p * i > n) break;
            spf[p * i] = p;                // p is the smallest prime of p*i
        }
    }
    return spf;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<int> primes;
    vector<int> spf = linearSieve(n, primes);
    long long sum = 0;
    for (int v = 2; v <= n; ++v) sum += spf[v];
    cout << primes.size() << ' ' << sum << "\n";
}
