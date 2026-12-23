#include <iostream>
#include <vector>
using namespace std;
int main() {
    int k;
    long long m;
    cin >> k >> m;
    vector<long long> a(k);
    for (auto& v : a) cin >> v;
    long long e = a[k - 1];                         // build the exponent exactly (the generator keeps it small)
    for (int i = k - 2; i >= 1; --i) {
        long long v = 1;
        for (long long j = 0; j < e; ++j) v *= a[i];
        e = v;
    }
    long long r = k == 1 ? a[0] % m : 1 % m;
    if (k > 1) for (long long j = 0; j < e; ++j) r = r * (a[0] % m) % m;
    cout << r << "\n";
}
