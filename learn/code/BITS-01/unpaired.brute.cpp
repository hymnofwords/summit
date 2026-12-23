#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
int main() {
    int n;
    scanf("%d", &n);
    vector<ull> a(n);
    for (ull& x : a) scanf("%llu", &x);
    vector<ull> once;
    for (int i = 0; i < n; ++i) {
        int cnt = 0;
        for (int j = 0; j < n; ++j) cnt += a[j] == a[i];
        if (cnt == 1) once.push_back(a[i]);
    }
    sort(once.begin(), once.end());
    printf("%llu %llu\n", once[0], once[1]);
}
