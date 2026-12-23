// balance: n moves (each between -10^9 and 10^9) applied to a balance that starts at 0.
// Print: the first move after which the balance is negative (or -1), the lowest balance after any move,
// and how many moves leave the balance at exactly 0.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n;
    scanf("%d", &n);
    ll balance = 0, lowest = LLONG_MAX;
    int firstBelow = -1, zeros = 0;
    for (int i = 1; i <= n; ++i) {
        ll m;
        scanf("%lld", &m);
        balance += m;
        lowest = min(lowest, balance);
        if (balance < 0 && firstBelow == -1) firstBelow = i;
        if (balance == 0) ++zeros;
    }
    printf("%d %lld %d\n", firstBelow, lowest, zeros);
}
