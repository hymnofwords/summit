// Smallest permutation with no fixed place, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    if (n == 1) { puts("-1"); return 0; }
    // [region snippet]
    vector<int> p;
    int i = 1;
    while (n - i + 1 >= 4 || n - i + 1 == 2) { p.push_back(i + 1); p.push_back(i); i += 2; }
    if (i <= n) { p.push_back(i + 1); p.push_back(i + 2); p.push_back(i); }
    // [endregion]
    for (size_t j = 0; j < p.size(); ++j) printf("%d%c", p[j], j + 1 < p.size() ? ' ' : '\n');
}
