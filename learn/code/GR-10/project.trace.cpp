#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    printf("Projects: A earns 8, B earns 7, C costs 5, D costs 20. A needs C; B needs C and D.\n");
    printf("\n");
    printf("| chosen | profit |\n");
    printf("|:---|:---:|\n");
    printf("| nothing | 0 |\n");
    printf("| A, C | 3 |\n");
    printf("| B, C, D | -18 |\n");
    printf("| A, B, C, D | -10 |\n");
    printf("\n");
    printf("Total positive profit 15, minimum cut 12, answer 3.\n");
}
