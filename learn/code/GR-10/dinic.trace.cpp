#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    printf("The same network. Layers are distances from the source in the residual graph.\n");
    printf("\n");
    printf("| phase | layers of 1, 2, 3, 4 | paths pushed | total |\n");
    printf("|:---:|:---:|:---|:---:|\n");
    printf("| 1 | 0, 1, 1, 2 | 1-2-4 by 2, 1-3-4 by 2 | 4 |\n");
    printf("| 2 | 0, 1, 2, 3 | 1-2-3-4 by 1 | 5 |\n");
    printf("| 3 | sink unreachable | - | 5 |\n");
}
