// Every labelled tree on n >= 3 towns has a Pruefer code; degree = 1 + appearances.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<int> d(n);
    for (int& x : d) cin >> x;
    bool found = false;
    if (n == 1) found = d[0] == 0;
    else if (n == 2) found = d[0] == 1 && d[1] == 1;
    else {
        vector<int> code(n - 2);
        for (bool more = true; more && !found;) {
            vector<int> deg(n, 1);
            for (int v : code) ++deg[v];
            found = deg == d;
            more = false;
            for (int& x : code) {
                if (++x < n) { more = true; break; }
                x = 0;
            }
        }
    }
    puts(found ? "YES" : "NO");
}
