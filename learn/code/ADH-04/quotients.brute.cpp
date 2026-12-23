#include <bits/stdc++.h>
using namespace std;
int main() {
    long long n;
    scanf("%lld", &n);
    set<long long> values;
    for (long long k = 1; k <= n; ++k) values.insert(n / k);
    printf("%d\n", (int)values.size());
}
