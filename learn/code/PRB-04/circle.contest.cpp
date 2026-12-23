#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// n coins in a circle; a turn removes 1 to k neighbouring coins; whoever takes the last coin wins
bool firstWins(int n, int k) {
    if (n <= k) return true;                 // take everything
    if (k == 1) return n % 2 == 1;           // single coins: only the parity matters
    return false;                            // the second player breaks the circle symmetrically and mirrors
}
// [endregion]
int main() {
    int n, k;
    cin >> n >> k;
    cout << (firstWins(n, k) ? "First" : "Second") << "\n";
}
