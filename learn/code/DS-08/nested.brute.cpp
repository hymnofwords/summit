// Reference for nested.teach.cpp: check every ordered pair.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; cin >> n; vector<long long> l(n), r(n); for (int i = 0; i < n; i++) cin >> l[i] >> r[i];
    long long c = 0;
    for (int a = 0; a < n; a++) for (int b = 0; b < n; b++) if (a != b && l[a] < l[b] && r[b] < r[a]) c++;
    cout << c << '\n';
}
