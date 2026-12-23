#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("Two jars, holding 1 and 2 cookies. Each draw picks one of the 2 jars.\n\n| jars with 1 | jars with 2 | equation | expected draws |\n|:---:|:---:|:---|:---:|\n");
    double e10 = 2.0 / 1, e20 = (2 + 2 * e10) / 2, e01 = (2 + e10) / 1, e11 = (2 + e01 + e20) / 2;
    printf("| 0 | 0 | nothing left | 0 |\n| 1 | 0 | E = (2 + 1x0) / 1 | %.2f |\n| 2 | 0 | E = (2 + 2x%.2f) / 2 | %.2f |\n| 0 | 1 | E = (2 + 1x%.2f) / 1 | %.2f |\n| 1 | 1 | E = (2 + 1x%.2f + 1x%.2f) / 2 | %.2f |\n", e10, e10, e20, e10, e01, e01, e20, e11);
    printf("\nThe answer for jars 1 and 2 is %.2f draws.\n", e11);
}
