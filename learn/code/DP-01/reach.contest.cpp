// Fewest operations to build a number, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    // [region snippet]
    vector<int> steps(n + 1, 0);
    for (int v = 2; v <= n; ++v) {
        steps[v] = steps[v - 1] + 1;
        if (v % 2 == 0) steps[v] = min(steps[v], steps[v / 2] + 1);
        if (v % 3 == 0) steps[v] = min(steps[v], steps[v / 3] + 1);
    }
    // [endregion]
    printf("%d\n", steps[n]);
}
