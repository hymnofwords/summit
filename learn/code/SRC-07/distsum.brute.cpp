#include <bits/stdc++.h>
using namespace std;
int main() {
    int M, k, S;
    scanf("%d %d %d", &M, &k, &S);
    long long count = 0;
    for (int mask = 0; mask < (1 << M); ++mask) {
        if (__builtin_popcount(mask) != k) continue;
        int sum = 0;
        for (int i = 0; i < M; ++i) if (mask >> i & 1) sum += i + 1;
        count += sum == S;
    }
    printf("%lld\n", count);
}
