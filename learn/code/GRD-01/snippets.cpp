// Short pieces quoted in GRD-01. Each region compiles and is checked by the asserts in main.
#include <bits/stdc++.h>
using namespace std;

// [region compare-fractions]
// Compare a/b with c/d for positive b and d without any division: a/b < c/d exactly when a*d < c*b.
// Use long long: two values near 10^9 already multiply past what an int holds.
bool fractionLess(long long a, long long b, long long c, long long d) { return a * d < c * b; }
// [endregion]

// [region two-keys]
// Sort by the first key, and break ties by the second key (largest second key first), then by original position.
// The last rule makes the order fully decided, so the result never depends on the sort's internal choices.
vector<int> orderByTwoKeys(const vector<pair<int, int>>& items) {
    vector<int> order(items.size());
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [&](int x, int y) {
        if (items[x].first != items[y].first) return items[x].first < items[y].first;
        if (items[x].second != items[y].second) return items[x].second > items[y].second;
        return x < y;
    });
    return order;
}
// [endregion]

// [region kennels-multiset]
// The same housing rule when the kennels arrive in no order and get used up: keep them in a multiset, and for each dog
// (smallest first) take the smallest kennel that is at least as big. lower_bound finds it in log time.
int dogsHousedMultiset(vector<int> dogs, const vector<int>& kennels) {
    sort(dogs.begin(), dogs.end());
    multiset<int> free(kennels.begin(), kennels.end());
    int housed = 0;
    for (int dog : dogs) {
        auto it = free.lower_bound(dog);               // first kennel with size >= dog
        if (it == free.end()) break;                   // nothing fits this dog, and no bigger dog will fit either
        free.erase(it);                                // one erased element, not every kennel of that size
        ++housed;
    }
    return housed;
}
// [endregion]

// [region pairs-two-pointers]
// Largest with smallest using two pointers walking towards each other. Assumes an even count.
long long heaviestPair(vector<long long> a) {
    sort(a.begin(), a.end());
    long long worst = 0;
    for (size_t lo = 0, hi = a.size() - 1; lo < hi; ++lo, --hi) worst = max(worst, a[lo] + a[hi]);
    return worst;
}
// [endregion]

int main() {
    assert(fractionLess(1, 3, 1, 2) && !fractionLess(1, 2, 1, 3) && !fractionLess(2, 4, 1, 2));
    assert(fractionLess(999999999, 1000000000, 1000000000, 999999999));
    vector<pair<int, int>> items = {{2, 5}, {1, 1}, {2, 9}, {1, 1}, {2, 5}};
    assert(orderByTwoKeys(items) == vector<int>({1, 3, 2, 0, 4}));
    assert(dogsHousedMultiset({30, 12, 20, 45, 18}, {25, 15, 50, 20, 10, 35}) == 5);
    assert(dogsHousedMultiset({5, 5, 5}, {5, 9}) == 2);
    assert(dogsHousedMultiset({}, {1}) == 0);
    assert(heaviestPair({9, 2, 7, 4, 8, 3}) == 11);
    assert(heaviestPair({5, 5}) == 10);
    cout << "snippets ok\n";
}
