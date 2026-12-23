// LNG-05.01 Example 2, two long strips and two short ones.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region path]
    long long w, h, d;
    cin >> w >> h >> d;
    cout << 2 * d * (w + 2 * d) + 2 * d * h << "\n";
    // [endregion]
}
