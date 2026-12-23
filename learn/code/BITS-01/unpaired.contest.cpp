#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
int main() {
    int n;
    scanf("%d", &n);
    vector<ull> a(n);
    for (ull& x : a) scanf("%llu", &x);
    sort(a.begin(), a.end());
    vector<ull> once;
    for (int i = 0; i < n;) {
        int j = i;
        while (j < n && a[j] == a[i]) ++j;
        if (j - i == 1) once.push_back(a[i]);
        i = j;
    }
    printf("%llu %llu\n", once[0], once[1]);
}
