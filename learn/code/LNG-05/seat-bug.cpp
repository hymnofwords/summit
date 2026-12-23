// LNG-05.02 Example 1 without the shift: the last seat of a row goes wrong.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region bug]
    long long s, k;
    cin >> s >> k;
    cout << s / k + 1 << " " << s % k << "\n";
    // [endregion]
}
