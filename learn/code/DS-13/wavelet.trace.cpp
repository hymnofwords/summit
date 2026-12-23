#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    printf("Values 5 1 7 2 split by their highest of three bits.\n\n| position | value | bit | goes |\n|:---:|:---:|:---:|:---:|\n");
    int a[4] = {5, 1, 7, 2};
    for (int i = 0; i < 4; ++i) printf("| %d | %d | %d | %s |\n", i + 1, a[i], a[i] >> 2 & 1, (a[i] >> 2 & 1) ? "right" : "left");
    printf("\nThe next level holds 1 2 on the left and 5 7 on the right, each in the original order.\n");
}
