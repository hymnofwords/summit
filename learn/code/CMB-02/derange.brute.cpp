#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, k;
    cin >> n >> k;
    vector<int> p(n);
    iota(p.begin(), p.end(), 0);
    long long count = 0;
    do {
        int fixed = 0;
        for (int i = 0; i < n; ++i) fixed += p[i] == i;
        count += fixed == k;
    } while (next_permutation(p.begin(), p.end()));
    cout << count << "\n";
}
