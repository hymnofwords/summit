// Slide game, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    static char buf[300000];
    scanf("%d %d %s", &n, &k, buf);
    // [region snippet]
    vector<int> lose(n + 2, 0);                             // lose[i] = losing squares among i..n-1
    int total = 0;
    for (int i = n - 1; i >= 0; --i) {
        lose[i] = lose[i + 1];
        if (buf[i] == '#') continue;
        bool win = lose[i + 1] - lose[min(n - 1, i + k) + 1] > 0;
        total += win;
        lose[i] += !win;
    }
    // [endregion]
    printf("%d\n", total);
}
