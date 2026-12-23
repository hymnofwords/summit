// LNG-05.02 Check: walks from seat to seat; for large numbers takes whole rows away first.
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long s, k; cin >> s >> k;
    long long row = 1;
    if (s / k > 1'000'000) { long long skip = s / k - 1; row += skip; s -= skip * k; }
    while (s > k) { s -= k; row++; }
    cout << row << " " << s << "\n";
}
