#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    // [region snippet]
    vector<int> a(n);
    for (int& x : a) scanf("%d", &x);
    nth_element(a.begin(), a.begin() + (k - 1), a.end());      // the library's quickselect, O(n) on average
    printf("%d\n", a[k - 1]);
    // [endregion]
}
