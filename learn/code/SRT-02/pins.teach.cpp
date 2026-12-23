// pins: n closed intervals [l, r]. Choose as few points as possible so that every interval contains at least one chosen point. Print how many.
#include <bits/stdc++.h>
using namespace std;

// [region solve]
// Sort by right end. Take the first interval that is not pinned yet and pin it at its RIGHT end: that point stabs as many
// of the remaining intervals as any point of this interval can.
int minPins(vector<pair<int, int>> iv) {                      // pair = (l, r)
    sort(iv.begin(), iv.end(), [](const pair<int, int>& a, const pair<int, int>& b) { return a.second < b.second; });
    int pins = 0;
    long long lastPin = LLONG_MIN;
    for (auto [l, r] : iv) {
        if (l > lastPin) {                                   // not stabbed by the latest pin
            lastPin = r;
            ++pins;
        }
    }
    return pins;
}
// [endregion]

int main() {
    int n;
    scanf("%d", &n);
    vector<pair<int, int>> iv(n);
    for (auto& [l, r] : iv) scanf("%d %d", &l, &r);
    printf("%d\n", minPins(iv));
}
