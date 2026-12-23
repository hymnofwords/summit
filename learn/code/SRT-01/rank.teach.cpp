#include <bits/stdc++.h>
using namespace std;

struct Record { int rank, id; };

int main() {
    int n;
    cin >> n;
    vector<Record> records(n);
    int maxRank = 0;
    for (auto& r : records) { cin >> r.rank >> r.id; maxRank = max(maxRank, r.rank); }
    vector<int> start(maxRank + 2, 0);
    for (auto& r : records) ++start[r.rank + 1];
    for (int k = 0; k <= maxRank; ++k) start[k + 1] += start[k];     // start[k] = first output place of rank k
    vector<int> out(n);
    for (auto& r : records) out[start[r.rank]++] = r.id;              // input order, so equal ranks stay in order
    for (int i = 0; i < n; ++i) cout << out[i] << (i + 1 < n ? ' ' : '\n');
}
