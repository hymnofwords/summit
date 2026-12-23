// The safe dial, contest version: one running remainder, with a sign fix instead of a second %.
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long m;
    int n;
    scanf("%lld %d", &m, &n);
    // [region snippet]
    long long position = 0;
    int zeros = 0;
    for (int i = 0; i < n; ++i) {
        long long t;
        scanf("%lld", &t);
        position += t % m;                                // t % m is in (-m, m), position in [0, m): sum in (-m, 2m)
        if (position < 0) position += m;
        if (position >= m) position -= m;
        zeros += position == 0;
    }
    // [endregion]
    printf("%lld %d\n", position, zeros);
}
