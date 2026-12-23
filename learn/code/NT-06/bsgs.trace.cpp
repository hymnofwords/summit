#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    printf("Solve 3^x = 13 (mod 17). Step size 5.\n\nBaby table, value 13 * 3^j mod 17:\n\n| j | value |\n|:---:|:---:|\n");
    int v = 13;
    for (int j = 1; j <= 5; ++j) { v = v * 3 % 17; printf("| %d | %d |\n", j, v); }
    printf("\nGiant steps, value 3^(5i) mod 17:\n\n| i | value | in the table |\n|:---:|:---:|:---:|\n");
    int g = 243 % 17, e = 1;
    for (int i = 1; i <= 2; ++i) { e = e * g % 17; int b = 13, at = 0; for (int j = 1; j <= 5; ++j) { b = b * 3 % 17; if (b == e) at = j; } if (at) printf("| %d | %d | yes, j = %d |\n", i, e, at); else printf("| %d | %d | no |\n", i, e); if (at) { printf("\nx = 5 * %d - %d = %d.\n", i, at, 5 * i - at); break; } }
}
