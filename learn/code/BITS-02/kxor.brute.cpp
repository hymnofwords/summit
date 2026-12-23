#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, K;
    scanf("%d %d", &n, &K);
    vector<int> a(n);
    for (auto& x : a) scanf("%d", &x);
    long long answer = 0;
    for (int i = 0; i < n; ++i) {
        int x = 0;
        for (int j = i; j < n; ++j) { x ^= a[j]; answer += x == K; }
    }
    printf("%lld\n", answer);
}
