#include <bits/stdc++.h>
using namespace std;

int main() {
    long long limit, start;
    int q;
    scanf("%lld %lld %d", &limit, &start, &q);
    __int128 value = start;
    for (int i = 1; i <= q; ++i) {
        char op;
        long long x;
        scanf(" %c %lld", &op, &x);
        if (op == '+') value += x;
        else if (op == '-') value -= x;
        else value *= x;
        if (value < 0 || value > limit) {
            printf("%d\n", i);
            return 0;
        }
    }
    puts("0");
}
