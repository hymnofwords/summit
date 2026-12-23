// windowrange: n numbers and a window length k. For every window of k neighbours, take (largest - smallest).
// Print the sum of these differences over all n-k+1 windows.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region solve]
ll sumOfRanges(const vector<int>& a, int k) {
    multiset<int> window;                       // the values now in the window; duplicates allowed
    ll total = 0;
    for (int i = 0; i < (int)a.size(); ++i) {
        window.insert(a[i]);                    // the new value comes in
        if (i >= k) window.erase(window.find(a[i - k]));   // erase ONE copy of the old value
        if (i >= k - 1) total += (ll)*window.rbegin() - *window.begin();   // largest - smallest
    }
    return total;
}
// [endregion]

int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    vector<int> a(n);
    for (int& x : a) scanf("%d", &x);
    printf("%lld\n", sumOfRanges(a, k));
}
