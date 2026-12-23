// displace: n and M. Count the permutations p of 1..n with |p_1 - 1| + |p_2 - 2| + ... + |p_n - n| <= M.
#include <bits/stdc++.h>
using namespace std;
int n, M;
bool used[16];
long long answer = 0;
void go(int pos, int total) {
    if (pos > n) { ++answer; return; }
    for (int v = 1; v <= n; ++v) {
        if (used[v]) continue;
        int t = total + abs(v - pos);
        if (t > M) continue;                       // already too much displacement
        used[v] = true;
        go(pos + 1, t);
        used[v] = false;
    }
}
int main() {
    scanf("%d %d", &n, &M);
    go(1, 0);
    printf("%lld\n", answer);
}
