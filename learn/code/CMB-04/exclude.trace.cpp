#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("Numbers from 1 to 30 divisible by none of 2, 3, 5.\n\n| chosen conditions | lcm | numbers up to 30 | sign |\n|:---|:---:|:---:|:---:|\n");
    int d[3] = {2, 3, 5}, total = 0;
    for (int mask : {0, 1, 2, 4, 3, 5, 6, 7}) {
        int l = 1; string s;
        for (int i = 0; i < 3; ++i) if (mask >> i & 1) l = lcm(l, d[i]), s += (s.empty() ? "" : " and ") + to_string(d[i]);
        int sign = __builtin_popcount(mask) % 2 ? -1 : 1;
        total += sign * (30 / l);
        printf("| %s | %d | %d | %s |\n", s.empty() ? "none" : s.c_str(), l, 30 / l, sign > 0 ? "+" : "-");
    }
    printf("\nSigned total: %d.\n", total);
}
