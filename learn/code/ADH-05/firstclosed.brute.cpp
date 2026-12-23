#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, p;
    scanf("%d %d", &n, &p);
    for (int i = 1; i <= n; ++i) if (i >= p) { printf("%d\n", i); return 0; }
    printf("%d\n", n + 1);
}
