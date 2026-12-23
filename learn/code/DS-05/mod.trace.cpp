#include <bits/stdc++.h>
using namespace std;
// m = 5, entries 3 -4 5 -3 2: remainders of the balances, and the longest stretch whose sum is a multiple of 5.
int main() {
    vector<long long> a = {3, -4, 5, -3, 2};
    long long m = 5, bal = 0;
    map<long long, int> first;
    first[0] = 0;
    int best = 0;
    cout << "| moment i | entry | balance | `balance % 5` (C++) | remainder in 0..4 | first moment with it | stretch |\n|---:|---:|---:|---:|---:|---:|---|\n";
    cout << "| 0 | - | 0 | 0 | 0 | 0 | - |\n";
    for (int i = 1; i <= (int)a.size(); ++i) {
        bal += a[i - 1];
        long long r = ((bal % m) + m) % m;
        string note = "-";
        int f;
        auto it = first.find(r);
        if (it == first.end()) { first[r] = i; f = i; }
        else { f = it->second; best = max(best, i - f); note = "entries " + to_string(f + 1) + ".." + to_string(i) + ", length " + to_string(i - f); }
        cout << "| " << i << " | " << a[i - 1] << " | " << bal << " | " << bal % m << " | " << r << " | " << f << " | " << note << " |\n";
    }
    cout << "\nThe longest stretch with a sum that is a multiple of 5 has length " << best << ".\n";
}
