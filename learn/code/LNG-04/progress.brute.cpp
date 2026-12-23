// LNG-04.04 Check: try every percentage from 100 down and take the first that is not too large.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int t; cin >> t;
    while (t--) { long long a, b; cin >> a >> b; int p = 100; while ((__int128)p * b > (__int128)a * 100) p--; cout << p << "\n"; }
}
