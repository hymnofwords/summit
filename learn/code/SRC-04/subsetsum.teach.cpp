// subsetsum: n and S, then n positive numbers. Count the subsets (choose any of the n items, no repeats)
// whose sum is exactly S.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int n;
ll S, answer = 0;
vector<ll> a, rest;
void go(int i, ll sum) {
    if (sum > S || sum + rest[i] < S) return;       // too big already, or cannot reach S any more
    if (i == n) { ++answer; return; }
    go(i + 1, sum + a[i]);
    go(i + 1, sum);
}
int main() {
    scanf("%d %lld", &n, &S);
    a.resize(n);
    for (auto& x : a) scanf("%lld", &x);
    rest.assign(n + 1, 0);
    for (int i = n - 1; i >= 0; --i) rest[i] = rest[i + 1] + a[i];
    go(0, 0);
    printf("%lld\n", answer);
}
