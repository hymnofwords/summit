#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    printf("Capacities 1->2: 3, 1->3: 2, 2->3: 1, 2->4: 2, 3->4: 3.\n");
    printf("\n");
    printf("| search | shortest path | bottleneck | total |\n");
    printf("|:---:|:---|:---:|:---:|\n");
    printf("| 1 | 1, 2, 4 | 2 | 2 |\n");
    printf("| 2 | 1, 3, 4 | 2 | 4 |\n");
    printf("| 3 | 1, 2, 3, 4 | 1 | 5 |\n");
    printf("| 4 | none | - | 5 |\n");
}
