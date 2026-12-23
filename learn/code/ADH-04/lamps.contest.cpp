// Switching lamps in pairs, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    static char buffer[200005];
    scanf("%d %s", &n, buffer);
    // [region snippet]
    int lit = 0;
    for (int i = 0; i < n; ++i) lit += buffer[i] == '1';
    bool ok = (n == 1) ? lit == 0 : lit % 2 == 0;
    // [endregion]
    puts(ok ? "YES" : "NO");
}
