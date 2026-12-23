#include <bits/stdc++.h>
using namespace std;

int main() {
    string s = "0010000000000110";                           // 16 lamps, broken: 3, 14, 15
    int n = s.size(), q = 0;
    printf("Sixteen lamps. Lamps 3, 14 and 15 are broken, and the program does not know that.\n\n");
    printf("| question | range | reply | derived for the other half |\n|---:|---|---:|---|\n");
    auto count = [&](int l, int r) { int c = 0; for (int i = l; i <= r; ++i) c += s[i - 1] == '1'; return c; };
    vector<int> found;
    function<void(int, int, int)> go = [&](int l, int r, int c) {
        if (c == 0) return;
        if (c == r - l + 1) { for (int i = l; i <= r; ++i) found.push_back(i); return; }
        int m = (l + r) / 2, a = count(l, m);
        printf("| %d | %d..%d | %d | %d..%d holds %d - %d = %d |\n", ++q, l, m, a, m + 1, r, c, a, c - a);
        go(l, m, a);
        go(m + 1, r, c - a);
    };
    int total = count(1, n);
    printf("| %d | 1..%d | %d | the whole row |\n", ++q, n, total);
    go(1, n, total);
    printf("\nBroken:");
    for (int i : found) printf(" %d", i);
    printf(". Questions: %d, and the limit 1 + 3 x 4 = 13.\n", q);
}
