// LNG-04.05 Trace: add 0.1 again and again and compare with the true sum.
#include <bits/stdc++.h>
using namespace std;

template <class T> string off(int n) {
    T sum = 0, step = T(0.1L);
    for (int i = 0; i < n; i++) sum += step;
    ostringstream o;
    o << setprecision(2) << double(fabsl((long double)sum - n / 10.0L));
    return o.str();
}

int main() {
    cout << "| Additions of 0.1 | True sum | `float` is off by | `double` is off by | `long double` is off by |\n|---:|---:|---:|---:|---:|\n";
    for (auto [name, n] : vector<pair<string, int>>{{"10", 10}, {"1,000", 1000}, {"100,000", 100'000}, {"10,000,000", 10'000'000}})
        cout << "| " << name << " | " << n / 10 << " | " << off<float>(n) << " | " << off<double>(n) << " | " << off<long double>(n) << " |\n";
}
