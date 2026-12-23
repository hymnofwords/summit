#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    vector<int> open(n + 1, 0);
    for (int pass = 1; pass <= n; ++pass)
        for (int d = pass; d <= n; d += pass) open[d] ^= 1;
    printf("%d\n", (int)count(open.begin(), open.end(), 1));
}
