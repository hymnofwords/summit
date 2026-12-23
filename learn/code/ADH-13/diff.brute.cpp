#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<int> p(n);
    for (int& v : p) cin >> v;
    if (n > 1 && p[0] > p[1]) for (int& v : p) v = n + 1 - v;
    for (int v : p) cout << v << " ";
    cout << "ok\n";
}
