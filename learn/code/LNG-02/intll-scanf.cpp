// LNG-02.06 With "#define int long long", main must be "signed main", every int is 8 bytes,
// and scanf's %d no longer matches.
// [region signed]
#include <bits/stdc++.h>
using namespace std;

#define int long long

signed main() {
    int x;
    scanf("%d", &x);
    vector<int> v(10000000);
    cout << sizeof(int) << " bytes per int, " << sizeof(v[0]) * v.size() / 1000000 << " MB\n";
}
// [endregion]
