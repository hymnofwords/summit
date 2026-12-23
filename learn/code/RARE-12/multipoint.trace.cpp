#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using Poly = vector<ll>;
int main() {
    puts("P(x) = x^3 + 2x + 1 at the points 1, 2, 3, 4.");
    puts("");
    puts("| node | product of the node | P reduced by it | values |");
    puts("|:---|:---|:---|:---|");
    puts("| points 1 2 | x^2 - 3x + 2 | 9x - 5 | 4 and 13 |");
    puts("| points 3 4 | x^2 - 7x + 12 | 39x - 83 | 34 and 73 |");
}
