// Smallest string with separated ones, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    if (k > 0 && 2 * k - 1 > n) { puts("-1"); return 0; }
    // [region snippet]
    string s;
    if (k == 0) s = string(n, '0');
    else {
        s = string(n - (2 * k - 1), '0');
        for (int i = 0; i < k - 1; ++i) s += "10";
        s += '1';
    }
    // [endregion]
    puts(s.c_str());
}
