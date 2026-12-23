#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<int> a(n);
    for (int& x : a) scanf("%d", &x);
    sort(a.begin(), a.end());
    for (int i = 0; i < m; ++i) printf("%d%c", a[i], i + 1 == m ? '\n' : ' ');
}
