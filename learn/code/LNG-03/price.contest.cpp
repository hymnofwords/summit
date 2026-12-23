// LNG-03.07 Example 2 with printf: %02lld pads with a zero to two digits.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region price]
    long long c;
    while (scanf("%lld", &c) == 1) printf("%lld.%02lld\n", c / 100, c % 100);
    // [endregion]
}
