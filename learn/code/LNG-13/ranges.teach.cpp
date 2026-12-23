#include <bits/stdc++.h>
using namespace std;

// Sum of positions l..r-1, walking two pointers through the block.
long long sumRange(const int* first, const int* last) {
    long long total = 0;
    for (const int* p = first; p != last; ++p) total += *p;
    return total;
}

int main() {
    int n, q;
    cin >> n >> q;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    while (q--) {
        int l, r;
        cin >> l >> r;
        cout << sumRange(a.data() + l, a.data() + r) << "\n";
    }
}
