// LNG-02.02 Mixing printf with cout after the fast I/O line: the lines come out in the wrong order.
// [region order]
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "line 1 (cout)\n";
    printf("line 2 (printf)\n");
    cout << "line 3 (cout)\n";
}
// [endregion]
