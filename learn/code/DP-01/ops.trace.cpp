#include <bits/stdc++.h>
using namespace std;
// Fewest operations (+1, x2, x3) to turn 1 into n, for n up to 13, with the best last operation.
int main() {
    int n = 13;
    vector<int> steps(n + 1, 0);
    vector<string> how(n + 1, "start");
    printf("| value | via +1 | via x2 | via x3 | steps | best last operation |\n|---:|---:|---:|---:|---:|:---|\n| 1 | - | - | - | 0 | start |\n");
    for (int v = 2; v <= n; ++v) {
        int a = steps[v - 1] + 1, b = v % 2 == 0 ? steps[v / 2] + 1 : 1000, c = v % 3 == 0 ? steps[v / 3] + 1 : 1000;
        steps[v] = min({a, b, c});
        how[v] = steps[v] == a ? "+1 from " + to_string(v - 1) : steps[v] == b ? "x2 from " + to_string(v / 2) : "x3 from " + to_string(v / 3);
        printf("| %d | %d | %s | %s | %d | %s |\n", v, a, b < 1000 ? to_string(b).c_str() : "-", c < 1000 ? to_string(c).c_str() : "-", steps[v], how[v].c_str());
    }
    printf("\nWalking back from 13: ");
    int v = n;
    while (v > 1) {
        printf("%d <- ", v);
        v = steps[v] == steps[v - 1] + 1 ? v - 1 : (v % 2 == 0 && steps[v] == steps[v / 2] + 1 ? v / 2 : v / 3);
    }
    printf("1, which is %d operations.\n", steps[n]);
}
