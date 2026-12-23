#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    vector<int> lamp(n + 2, 0);
    while (q--) {
        int l, r;
        scanf("%d %d", &l, &r);
        for (int i = l; i <= r; ++i) lamp[i] ^= 1;               // flip every lamp one by one
    }
    int lit = 0;
    for (int i = 1; i <= n; ++i) lit += lamp[i];
    printf("%d\n", lit);
}
