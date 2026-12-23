// clampsum: n numbers and bounds lo <= hi. Clamp every number into [lo, hi].
// Print the sum of the clamped numbers and how many different values remain.
#include <bits/stdc++.h>
using namespace std;

// [region solve]
struct Summary {
    long long sum;
    size_t distinct;
};

Summary clampAll(vector<int>& a, int lo, int hi) {
    for (int& x : a) x = clamp(x, lo, hi);          // int&: the loop changes the vector itself
    long long sum = 0;
    for (int x : a) sum += x;                        // reading only: a cheap int copy is fine
    set<int> seen;
    for (const int& x : a) seen.insert(x);           // const auto& is the habit for anything bigger than an int
    return {sum, seen.size()};
}
// [endregion]

int main() {
    int n, lo, hi;
    scanf("%d %d %d", &n, &lo, &hi);
    vector<int> a(n);
    for (int& x : a) scanf("%d", &x);
    auto r = clampAll(a, lo, hi);
    printf("%lld\n%zu\n", r.sum, r.distinct);
}
