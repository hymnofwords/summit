#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("A dot product taken four lanes at a time.\n\n| step | indices | partial sum |\n|:---:|:---:|:---:|\n");
    int a[8] = {1, 2, 3, 4, 5, 6, 7, 8}, b[8] = {2, 2, 2, 2, 1, 1, 1, 1}, s = 0;
    for (int i = 0; i < 8; i += 4) { for (int j = i; j < i + 4; ++j) s += a[j] * b[j]; printf("| %d | %d to %d | %d |\n", i / 4 + 1, i, i + 3, s); }
}
