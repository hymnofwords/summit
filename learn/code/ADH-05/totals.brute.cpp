#include <bits/stdc++.h>
using namespace std;
int main() {
    long long total = 0, x;
    while (scanf("%lld", &x) == 1 && x != 0) {
        total += x;
        printf("%lld\n", total);
    }
}
