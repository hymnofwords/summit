#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("C(10, 3) modulo 7, using base-7 digits.\n\n| digit place | digit of 10 | digit of 3 | factor |\n|:---:|:---:|:---:|:---:|\n| units | 3 | 3 | C(3,3) = 1 |\n| sevens | 1 | 0 | C(1,0) = 1 |\n");
    long long c = 1;
    for (int i = 1; i <= 3; ++i) c = c * (10 - i + 1) / i;
    printf("\nProduct 1. Directly, C(10,3) = %lld and %lld mod 7 = %lld.\n", c, c, c % 7);
}
