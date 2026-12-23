// climbs: n k. Among the permutations of 1..n with exactly k places where a number is followed by a larger one,
// print the smallest in list order.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    for (int v = 1; v <= k; ++v) printf("%d ", v);
    for (int v = n; v > k; --v) printf("%d%c", v, v > k + 1 ? ' ' : '\n');
}
