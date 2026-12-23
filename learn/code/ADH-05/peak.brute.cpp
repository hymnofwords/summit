#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, p;
    scanf("%d %d", &n, &p);
    vector<int> h(n + 1);
    for (int i = 1; i <= n; ++i) h[i] = i <= p ? i : 2 * p - i;       // rises to p, then falls by one each place
    int best = 1;
    for (int i = 1; i <= n; ++i) if (h[i] > h[best]) best = i;
    printf("%d\n", best);
}
