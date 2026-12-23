// LNG-06.07 Example 1, contest version: the larger of (the smaller of a and b) and (the smaller of the larger one and c).
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region middle]
    long long a, b, c;
    cin >> a >> b >> c;
    cout << max(min(a, b), min(max(a, b), c)) << "\n";
    // [endregion]
}
