#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    // [region snippet]
    vector<array<int, 2>> key(n);
    vector<string> name(n);
    for (int i = 0; i < n; ++i) cin >> key[i][0] >> key[i][1] >> name[i];
    vector<int> id(n);
    iota(id.begin(), id.end(), 0);
    stable_sort(id.begin(), id.end(), [&](int a, int b) {      // one pass, with both keys in the comparator
        if (key[a][0] != key[b][0]) return key[a][0] < key[b][0];
        return key[a][1] > key[b][1];
    });
    for (int i : id) cout << key[i][0] << ' ' << key[i][1] << ' ' << name[i] << '\n';
    // [endregion]
}
