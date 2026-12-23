#include <bits/stdc++.h>
using namespace std;
// [region snippet]
// can the numbers be split into two groups? return the smallest possible difference of the sums
int smallestDifference(const vector<int>& a) {
    int total = accumulate(a.begin(), a.end(), 0);
    vector<bool> can(total / 2 + 1, false);
    can[0] = true;
    for (int x : a)
        for (int s = total / 2; s >= x; --s)          // downwards: each item used once
            if (can[s - x]) can[s] = true;
    int s = total / 2;
    while (!can[s]) --s;
    return total - 2 * s;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    cout << smallestDifference(a) << "\n";
}
