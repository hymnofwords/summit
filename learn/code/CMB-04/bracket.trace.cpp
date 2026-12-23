#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("Prefix `((`, total length 8, so 6 characters remain and the balance is 2.\n\n| opens still to place u | formula | count |\n|:---:|:---|:---:|\n");
    auto C = [](int n, int k) { if (k < 0 || k > n) return 0; int r = 1; for (int i = 1; i <= k; ++i) r = r * (n - i + 1) / i; return r; };
    printf("| all sequences with u = 2 | C(6,2) | %d |\n| bad ones | C(6,1) | %d |\n| good | difference | %d |\n", C(6, 2), C(6, 1), C(6, 2) - C(6, 1));
    printf("\n%d completions.\n", C(6, 2) - C(6, 1));
}
