#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    vector<int> a(n);
    for (int& x : a) scanf("%d", &x);
    sort(a.begin(), a.end());
    int mode = 0, modeCount = 0, once = 0;
    for (int i = 0; i < n;) {
        int j = i;
        while (j < n && a[j] == a[i]) ++j;
        if (j - i > modeCount) { modeCount = j - i; mode = a[i]; }
        if (j - i == 1) ++once;
        i = j;
    }
    int mex = 0;
    for (int x : a) if (x == mex) ++mex;           // sorted, so each value that equals mex pushes it up
    printf("%d %d %d %d\n", mode, modeCount, mex, once);
}
