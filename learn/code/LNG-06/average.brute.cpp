// LNG-06.07 Check: adds in __int128, where 1.8 * 10^19 fits.
#include <bits/stdc++.h>
using namespace std;
int main() {
    long long a, b; cin >> a >> b;
    cout << (long long)(((__int128)a + b) / 2) << "\n";
}
