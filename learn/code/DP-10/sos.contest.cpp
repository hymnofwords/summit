#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// for every value, how many array elements share no bit with it (values below 2^bits)
vector<ll> disjointPartners(const vector<int>& a, int bits) {
    vector<ll> f(1 << bits, 0);
    for (int x : a) ++f[x];
    for (int b = 0; b < bits; ++b)                              // after bit b: subsets differing in bits 0..b
        for (int mask = 0; mask < (1 << bits); ++mask)
            if (mask >> b & 1) f[mask] += f[mask ^ (1 << b)];
    vector<ll> answer;
    for (int x : a) answer.push_back(f[((1 << bits) - 1) ^ x]); // submasks of the complement
    return answer;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    for (ll c : disjointPartners(a, 20)) cout << c << " ";
    cout << "\n";
}
