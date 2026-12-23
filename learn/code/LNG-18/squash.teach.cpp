// squash: n numbers. Print their dense ranks (0 = smallest value, equal values share a rank) on one line.
// Then answer q queries "x": how many of the n numbers are smaller than x?
#include <bits/stdc++.h>
using namespace std;

// [region solve]
vector<int> values;                             // the sorted distinct values: rank r <-> values[r]

vector<int> compress(const vector<int>& a) {
    values = a;
    sort(values.begin(), values.end());
    values.erase(unique(values.begin(), values.end()), values.end());
    vector<int> rank(a.size());
    for (size_t i = 0; i < a.size(); ++i)
        rank[i] = lower_bound(values.begin(), values.end(), a[i]) - values.begin();
    return rank;
}

int countSmaller(const vector<int>& sortedAll, int x) {          // sortedAll keeps duplicates
    return lower_bound(sortedAll.begin(), sortedAll.end(), x) - sortedAll.begin();
}
// [endregion]

int main() {
    int n;
    scanf("%d", &n);
    vector<int> a(n);
    for (int& x : a) scanf("%d", &x);
    vector<int> r = compress(a);
    for (int i = 0; i < n; ++i) printf("%d%c", r[i], i + 1 == n ? '\n' : ' ');
    vector<int> sortedAll = a;
    sort(sortedAll.begin(), sortedAll.end());
    int q;
    scanf("%d", &q);
    while (q--) {
        int x;
        scanf("%d", &x);
        printf("%d\n", countSmaller(sortedAll, x));
    }
}
