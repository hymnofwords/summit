// Reference for above.teach: compares with the average as a long double (exact enough here:
// sums stay below 2^63 and differences are at least 1/n).
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<long long> t(n);
    long double s = 0;
    for (auto& x : t) { cin >> x; s += x; }
    long double avg = s / n;
    vector<int> idx;
    for (int i = 0; i < n; i++) if ((long double)t[i] > avg) idx.push_back(i);
    cout << idx.size() << "\n";
    if (idx.empty()) cout << "-\n";
    for (size_t k = 0; k < idx.size(); k++) cout << idx[k] << (k + 1 < idx.size() ? " " : "\n");
}
