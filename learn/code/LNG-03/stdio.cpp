// LNG-03.01 The same job as tickets, with C's scanf and printf.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region stdio]
    int adults, children, adultPrice, childPrice, paid;
    if (scanf("%d %d %d %d %d", &adults, &children, &adultPrice, &childPrice, &paid) != 5) return 1;
    int total = adults * adultPrice + children * childPrice;
    printf("%d %d\n", total, paid - total);
    // [endregion]
}
