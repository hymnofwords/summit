// pairs: 2m tasks with sizes. Put them into pairs; a pair's load is the sum. Make the heaviest load as small as possible.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    vector<long long> a(n);
    for (auto& x : a) scanf("%lld", &x);
    sort(a.begin(), a.end());
    long long worst = 0;
    for (int i = 0; i < n / 2; ++i) worst = max(worst, a[i] + a[n - 1 - i]);
    printf("%lld\n", worst);
}
