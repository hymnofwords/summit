#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using Poly = vector<ll>;
int main() {
    puts("Divide x^3 + 2x + 1 by x^2 - 3x + 2.");
    puts("");
    puts("| step | result |");
    puts("|:---|:---|");
    puts("| reverse both | 1 0 2 1 and 1 -3 2 |");
    puts("| quotient length | 2 |");
    puts("| inverse of 1 - 3x | 1 + 3x |");
    puts("| reversed quotient | 1 + 3x |");
    puts("| quotient | x + 3 |");
    puts("| remainder | 9x - 5 |");
}
