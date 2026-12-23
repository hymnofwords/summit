#include <bits/stdc++.h>
using namespace std;

int main() {
    long long nmax, vmax;
    cin >> nmax >> vmax;
    long long n;
    if (!(cin >> n) || n < 1 || n > nmax) { cout << "BAD N\n"; return 0; }
    vector<long long> a;
    long long x;
    while ((long long)a.size() < n && cin >> x) a.push_back(x);
    if ((long long)a.size() < n) { cout << "TOO FEW\n"; return 0; }
    for (size_t i = 0; i < a.size(); ++i)
        if (llabs(a[i]) > vmax) { cout << "OUT OF RANGE " << i + 1 << "\n"; return 0; }
    cout << (cin >> x ? "TOO MANY" : "OK") << "\n";
}
