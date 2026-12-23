#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    printf("Splitting vertex 4, which two routes want to share.\n");
    printf("\n");
    printf("| edge in the new graph | capacity | meaning |\n");
    printf("|:---|:---:|:---|\n");
    printf("| 2in to 2out | 1 | vertex 2 used once |\n");
    printf("| 3in to 3out | 1 | vertex 3 used once |\n");
    printf("| 2out to 4in | 1 | the road 2-4 |\n");
    printf("| 3out to 4in | 1 | the road 3-4 |\n");
    printf("| 4in to 4out | 1 | only one path may pass |\n");
}
