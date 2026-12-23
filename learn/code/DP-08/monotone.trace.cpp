#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    printf("Lines y = 2x, y = 4, y = -x + 9 added in order of falling slope; then queries.\n\n| x | 2x | 4 | -x + 9 | minimum |\n|:---:|:---:|:---:|:---:|:---:|\n");
    for (int x : {0, 2, 4, 6}) printf("| %d | %d | 4 | %d | %d |\n", x, 2 * x, 9 - x, min({2 * x, 4, 9 - x}));
}
