#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    // [region snippet]
    vector<int> a(n);
    for (int& x : a) scanf("%d", &x);
    partial_sort(a.begin(), a.begin() + m, a.end());       // the first m places hold the m smallest, in order
    for (int i = 0; i < m; ++i) printf("%d%c", a[i], i + 1 == m ? '\n' : ' ');
    // [endregion]
}
