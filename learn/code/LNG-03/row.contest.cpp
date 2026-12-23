// LNG-03.02 Example 1, contest version: the separator comes from the position.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region row]
    int n, first, gap;
    cin >> n >> first >> gap;
    for (int i = 0; i < n; i++) cout << first + i * gap << " \n"[i == n - 1];
    // [endregion]
}
