#include <bits/stdc++.h>
using namespace std;

int main() {
    long long nmax, vmax;
    string line;
    getline(cin, line);
    istringstream first(line);
    first >> nmax >> vmax;
    string rest, token;
    vector<long long> t;
    while (cin >> token) t.push_back(stoll(token));
    long long n = t.empty() ? 0 : t[0];
    if (n < 1 || n > nmax) { cout << "BAD N\n"; return 0; }
    long long have = 0;
    for (size_t i = 1; i < t.size(); ++i) ++have;
    if (have < n) { cout << "TOO FEW\n"; return 0; }
    for (long long i = 1; i <= n; ++i) {
        long long v = t[i];
        if (v > vmax || v < -vmax) { cout << "OUT OF RANGE " << i << "\n"; return 0; }
    }
    cout << (have > n ? "TOO MANY" : "OK") << "\n";
}
