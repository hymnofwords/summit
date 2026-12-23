// letters: a string of n lowercase letters and q queries "l r c" (1-based, inclusive). Print how many times c occurs in s[l..r].
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    static char buf[200005];
    scanf("%s", buf);
    vector<array<int, 26>> L(n + 1);
    L[0].fill(0);
    for (int i = 0; i < n; ++i) {
        L[i + 1] = L[i];
        ++L[i + 1][buf[i] - 'a'];
    }
    while (q--) {
        int l, r;
        char c;
        scanf("%d %d %c", &l, &r, &c);
        printf("%d\n", L[r][c - 'a'] - L[l - 1][c - 'a']);
    }
}
