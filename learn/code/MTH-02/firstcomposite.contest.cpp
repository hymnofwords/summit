#include <bits/stdc++.h>
using namespace std;

int main() {
    long long a, b, c, limit;
    scanf("%lld %lld %lld %lld", &a, &b, &c, &limit);
    for (long long n = 0; n <= limit; ++n) {
        long long v = a * n * n + b * n + c;
        bool prime = v >= 2;
        for (long long d = 2; prime && d * d <= v; ++d)
            if (v % d == 0) prime = false;
        if (!prime) { printf("%lld\n", n); return 0; }
    }
    puts("-1");
}
