#include <bits/stdc++.h>
using namespace std;
// The book's array 1 3 2 5 1 1 2 3 with target 8: a segment with sum exactly 8 (all numbers positive).
int main() {
    vector<long long> a = {1, 3, 2, 5, 1, 1, 2, 3};
    long long x = 8, sum = 0;
    int n = (int)a.size(), r = 0;
    cout << "| left pointer l | right pointer r (window is a[l..r-1]) | window | sum | what happens |\n|---:|---:|---|---:|---|\n";
    for (int l = 0; l < n; ++l) {
        while (r < n && sum < x) sum += a[r++];
        string w = "[";
        for (int i = l; i < r; ++i) w += (i > l ? " " : "") + to_string(a[i]);
        w += "]";
        if (sum == x) { cout << "| " << l << " | " << r << " | " << w << " | " << sum << " | sum is 8: found positions " << l << " to " << r - 1 << " |\n"; break; }
        cout << "| " << l << " | " << r << " | " << w << " | " << sum << " | not 8, move l on |\n";
        sum -= a[l];
    }
}
