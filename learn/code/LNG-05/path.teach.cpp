// LNG-05.01 Example 2: area of a path of width d around a bed of w by h.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region path]
    long long w, h, d;
    cin >> w >> h >> d;
    long long outer = (w + 2 * d) * (h + 2 * d);
    long long bed = w * h;
    cout << outer - bed << "\n";
    // [endregion]
}
