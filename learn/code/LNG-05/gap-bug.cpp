// LNG-05.08 Two reads inside one call: the order of the arguments is not promised.
#include <bits/stdc++.h>
using namespace std;

long long read() {
    long long x;
    cin >> x;
    return x;
}
long long difference(long long first, long long second) { return first - second; }

int main() {
    // [region bug]
    long long t = read();
    while (t--) cout << difference(read(), read()) << "\n";
    // [endregion]
}
