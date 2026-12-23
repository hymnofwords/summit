// Plate piles, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    // [region snippet]
    vector<int> tails;
    for (int i = 0; i < n; ++i) {
        int x;
        scanf("%d", &x);
        auto it = upper_bound(tails.begin(), tails.end(), x);
        if (it == tails.end()) tails.push_back(x);
        else *it = x;
    }
    // [endregion]
    printf("%d\n", (int)tails.size());
}
