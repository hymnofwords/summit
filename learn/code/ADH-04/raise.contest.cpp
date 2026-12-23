// Raise all but one, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<long long> a(n);
    for (auto& x : a) scanf("%lld", &x);
    // [region snippet]
    long long smallest = *min_element(a.begin(), a.end()), total = 0;
    for (long long x : a) total += x - smallest;
    // [endregion]
    printf("%lld\n", total);
}
