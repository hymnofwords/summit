// Reference for inversions.teach.cpp: check every pair.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; cin >> n; vector<long long> a(n); for (auto& v : a) cin >> v;
    long long c = 0;
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) c += a[i] > a[j];
    cout << c << '\n';
}
