#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    printf("Sum of floor((6i + 3) / 10) for i = 0..3.\n\n| i | 6i + 3 | floor |\n|:---:|:---:|:---:|\n");
    int total = 0;
    for (int i = 0; i < 4; ++i) { total += (6 * i + 3) / 10; printf("| %d | %d | %d |\n", i, 6 * i + 3, (6 * i + 3) / 10); }
    printf("\nTotal %d.\n", total);
}
