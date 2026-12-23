// LNG-04.07: the cast in the right place and in the wrong one.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region late]
    long long a, b;
    cin >> a >> b;
    __int128 right = (__int128)a * b;
    __int128 late = (__int128)(a * b);
    cout << (long long)(right / 1'000'000'000) << " " << (long long)(late / 1'000'000'000) << "\n";
    // [endregion]
}
