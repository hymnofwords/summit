// harshad: N. Count the integers x in 1..N that are divisible by their own digit sum.
#include <bits/stdc++.h>
using namespace std;
int main() {
    long long n;
    scanf("%lld", &n);
    long long count = 0;
    for (long long x = 1; x <= n; ++x) {
        int sum = 0;
        for (long long t = x; t > 0; t /= 10) sum += t % 10;
        if (x % sum == 0) ++count;
    }
    printf("%lld\n", count);
}
