#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    vector<int> a(n);
    for (int& x : a) scanf("%d", &x);
    int mode = -1, modeCount = 0, once = 0;
    for (int x : a) {
        int c = count(a.begin(), a.end(), x);
        if (c > modeCount || (c == modeCount && x < mode)) { modeCount = c; mode = x; }
        if (c == 1) ++once;                        // a value that appears once is met once
    }
    int mex = 0;
    while (count(a.begin(), a.end(), mex) > 0) ++mex;
    printf("%d %d %d %d\n", mode, modeCount, mex, once);
}
