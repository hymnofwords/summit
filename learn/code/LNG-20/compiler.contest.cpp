#include <bits/stdc++.h>
using namespace std;
// [region snippet]
// number of one bits over the whole array; the builtin becomes one instruction where the target has it
long long oneBits(const vector<unsigned long long>& a) {
    long long total = 0;
    for (auto x : a) total += __builtin_popcountll(x);
    return total;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<unsigned long long> a(n);
    for (auto& x : a) cin >> x;
    cout << oneBits(a) << "\n";
}
