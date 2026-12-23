#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    printf("Source 1, sink 4. One unit goes 1-2-3-4, then the second path uses the taken-back edge.\n");
    printf("\n");
    printf("| step | path in the residual graph | pushed | total |\n");
    printf("|:---:|:---|:---:|:---:|\n");
    printf("| 1 | 1, 2, 3, 4 | 1 | 1 |\n");
    printf("| 2 | 1, 3, 2, 4 | 1 | 2 |\n");
    printf("\n");
    printf("In step 2 the move from 3 to 2 cancels the unit sent from 2 to 3 earlier.\n");
}
