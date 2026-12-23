// LNG-05.05 Example 2, new height in one step.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region plant]
    long long h, p;
    int w;
    cin >> h >> p >> w;
    for (int i = 0; i < w; i++) h = h * (100 + p) / 100;
    cout << h << "\n";
    // [endregion]
}
