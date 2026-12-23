// LNG-03.01 Example 1, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region tickets]
    int a, c, pa, pc, paid;
    cin >> a >> c >> pa >> pc >> paid;
    int total = a * pa + c * pc;
    cout << total << " " << paid - total << "\n";
    // [endregion]
}
