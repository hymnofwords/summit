#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// coins on steps 1..n; a move takes some coins from one step down one step (step 0 is the floor)
bool firstWins(const vector<int>& step) {          // step[0] is step 1
    int x = 0;
    for (size_t i = 0; i < step.size(); i += 2) x ^= step[i];     // only odd-numbered steps matter
    return x != 0;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    cout << (firstWins(a) ? "first" : "second") << "\n";
}
