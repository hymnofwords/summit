#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("A 2 by 2 grid with 2 colours.\n\n| turn | cell groups that must match | unchanged grids |\n|:---:|:---:|:---:|\n| none | 4 | %d |\n| quarter | 1 | %d |\n| half | 2 | %d |\n| three quarters | 1 | %d |\n", 16, 2, 4, 2);
    printf("\n(16 + 2 + 4 + 2) / 4 = %d grids up to rotation.\n", (16 + 2 + 4 + 2) / 4);
}
