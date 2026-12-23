#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<int> rank(n), id(n);
    for (int i = 0; i < n; ++i) cin >> rank[i] >> id[i];
    vector<int> out;
    for (int r = 0; r <= 1000; ++r)                    // every rank in turn, then the records in input order
        for (int i = 0; i < n; ++i)
            if (rank[i] == r) out.push_back(id[i]);
    for (size_t i = 0; i < out.size(); ++i) cout << out[i] << (i + 1 < out.size() ? ' ' : '\n');
}
