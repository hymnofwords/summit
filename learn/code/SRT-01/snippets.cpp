// Short pieces quoted in SRT-01. Each region compiles and is checked by the asserts in main.
#include <bits/stdc++.h>
using namespace std;

// [region sort-check]
// A sort is correct when the result is in order AND holds exactly the same values as the input.
bool isCorrectSort(const vector<int>& original, const vector<int>& result) {
    return is_sorted(result.begin(), result.end()) &&
           is_permutation(original.begin(), original.end(), result.begin(), result.end());
}
// [endregion]

// [region index-sort]
// Sort the positions instead of the values, comparing by value and then by position.
// Equal values keep their original order, and the original array is left alone.
vector<int> orderOfPositions(const vector<int>& a) {
    vector<int> order(a.size());
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [&](int x, int y) { return a[x] != a[y] ? a[x] < a[y] : x < y; });
    return order;
}
// [endregion]

int main() {
    vector<int> a = {4, 7, 1, 9, 3, 5, 2}, s = a;
    sort(s.begin(), s.end());
    assert(isCorrectSort(a, s));
    assert(!isCorrectSort(a, {1, 2, 3, 4, 5, 7, 8}));                  // in order, but a value is wrong
    assert(!isCorrectSort(a, {1, 2, 3, 4, 5, 9, 7}));                  // right values, wrong order
    vector<int> b = {3, 1, 3, 2, 1};
    assert(orderOfPositions(b) == vector<int>({1, 4, 3, 0, 2}));
    cout << "snippets ok\n";
}
