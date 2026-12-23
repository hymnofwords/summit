#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    printf("DAG edges 1-3, 2-3, 3-4, 2-4.\n");
    printf("\n");
    printf("| matched edges | paths | count |\n");
    printf("|:---|:---|:---:|\n");
    printf("| none | 1, 2, 3, 4 | 4 |\n");
    printf("| 1-3 | 1-3, 2, 4 | 3 |\n");
    printf("| 1-3, 3-4 | 1-3-4, 2 | 2 |\n");
    printf("\n");
    printf("No third edge can be added, so two paths are needed.\n");
}
