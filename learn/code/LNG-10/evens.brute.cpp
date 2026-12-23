// Reference for evens.teach: reads every token first, then filters with an index loop over a reversed copy.
#include <bits/stdc++.h>
using namespace std;
int main() {
    vector<long long> all;
    long long x;
    while (cin >> x) all.push_back(x);
    reverse(all.begin(), all.end());
    vector<long long> keep;
    for (long long y : all) if (y % 2 == 0) keep.push_back(y);
    cout << keep.size() << "\n";
    if (keep.empty()) { cout << "none\n"; return 0; }
    for (size_t i = 0; i < keep.size(); i++) cout << keep[i] << (i + 1 < keep.size() ? " " : "\n");
}
