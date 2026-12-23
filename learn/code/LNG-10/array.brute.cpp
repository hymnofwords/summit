// Reference for array.*: uses std::vector and library algorithms instead of index loops.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<long long> v(n);
    for (auto& x : v) cin >> x;
    long long s = accumulate(v.begin(), v.end(), 0LL);
    reverse(v.begin(), v.end());
    for (size_t i = 0; i < v.size(); i++) cout << v[i] << (i + 1 < v.size() ? " " : "\n");
    cout << s << "\n";
}
