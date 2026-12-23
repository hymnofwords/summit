// LNG-06.04 Example 1, contest version: one line, two choices of a value.
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region messages]
    int n;
    cin >> n;
    cout << (n == 0 ? "no" : to_string(n)) << " new message" << (n == 1 ? "" : "s") << "\n";
    // [endregion]
}
