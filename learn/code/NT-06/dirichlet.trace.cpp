#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    printf("The constant 1 convolved with itself counts divisors.\n\n| n | pairs (d, n/d) | value |\n|:---:|:---|:---:|\n");
    for (int n = 1; n <= 6; ++n) { string s; int c = 0; for (int d = 1; d <= n; ++d) if (n % d == 0) { s += "(" + to_string(d) + "," + to_string(n / d) + ") "; ++c; } printf("| %d | %s| %d |\n", n, s.c_str(), c); }
}
