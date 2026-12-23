// Input: N k, then k positive numbers. Output: how many of 1..N are divisible by none of them.
#include <bits/stdc++.h>
using namespace std;
// [region solve]
long long divisibleByNone(long long N, const vector<long long>& d) {
    int k = d.size();
    long long total = 0;
    for (int set = 0; set < (1 << k); ++set) {
        long long l = 1;                                   // lcm of the chosen numbers
        for (int i = 0; i < k && l <= N; ++i)
            if (set >> i & 1) {
                long long step = d[i] / gcd(l, d[i]);
                l = step > N / l ? N + 1 : l * step;       // cap: anything above N counts nothing
            }
        long long term = l <= N ? N / l : 0;
        total += __builtin_popcount(set) % 2 ? -term : term;
    }
    return total;
}
// [endregion]
int main() {
    long long N; int k;
    cin >> N >> k;
    vector<long long> d(k);
    for (auto& x : d) cin >> x;
    cout << divisibleByNone(N, d) << "\n";
}
