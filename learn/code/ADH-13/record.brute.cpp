#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, limit, best = 0, v;
    cin >> n >> limit;
    while (cin >> v) best = max(best, v);
    cout << best << " ok\n";
}
