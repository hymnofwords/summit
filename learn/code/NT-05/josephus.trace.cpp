#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("Every third person leaves. w is the survivor position counted from 0.\n\n| people | (previous w + 3) mod people | survivor counted from 1 |\n|:---:|:---:|:---:|\n| 1 | 0 | 1 |\n");
    int w = 0;
    for (int n = 2; n <= 7; ++n) { int before = w; w = (w + 3) % n; printf("| %d | (%d + 3) mod %d = %d | %d |\n", n, before, n, w, w + 1); }
    printf("\nWith 7 people, person %d survives.\n", w + 1);
}
