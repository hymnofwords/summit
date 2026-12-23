// LNG-03.07 Example 1, contest version with printf.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region share]
    int t, m, s;
    if (scanf("%d", &t) != 1) return 1;
    while (t-- && scanf("%d %d", &m, &s) == 2) printf("%.9f\n", 3.6 * m / s);
    // [endregion]
}
