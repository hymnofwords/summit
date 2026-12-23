#include <bits/stdc++.h>
using namespace std;
int main() {
    vector<int> a = {2, 4, 6, 3};
    long long exact[7] = {0};
    printf("The numbers are 2, 4, 6, 3. Work from the largest divisor down.\n\n| d | divisible by d | pairs among them | minus larger multiples | gcd exactly d |\n|:---:|:---:|:---:|:---:|:---:|\n");
    for (int d = 6; d >= 1; --d) {
        int c = 0;
        for (int x : a) c += x % d == 0;
        long long pairs = c * (c - 1) / 2, sub = 0;
        for (int x = 2 * d; x <= 6; x += d) sub += exact[x];
        exact[d] = pairs - sub;
        printf("| %d | %d | %lld | %lld | %lld |\n", d, c, pairs, sub, exact[d]);
    }
}
