// LNG-05.02 Example 1, shift by one, split, shift back.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region seat]
    long long s, k;
    cin >> s >> k;
    s--;
    cout << s / k + 1 << " " << s % k + 1 << "\n";
    // [endregion]
}
