#include <bits/stdc++.h>
using namespace std;
// Passbook entries 2 -2 3 1 -4 5 -1 -1: the balance after every entry, and the first time each balance was seen.
int main() {
    vector<long long> a = {2, -2, 3, 1, -4, 5, -1, -1};
    map<long long, int> first;
    first[0] = 0;
    long long bal = 0;
    int best = 0, bl = 0, br = 0;
    cout << "| moment i | entry | balance | first moment with this balance | zero-sum stretch | longest so far |\n|---:|---:|---:|---:|---|---:|\n";
    cout << "| 0 | - | 0 | 0 | - | 0 |\n";
    for (int i = 1; i <= (int)a.size(); ++i) {
        bal += a[i - 1];
        string note = "-";
        auto it = first.find(bal);
        if (it == first.end()) { first[bal] = i; cout << "| " << i << " | " << a[i - 1] << " | " << bal << " | " << i << " (new) | " << note << " | " << best << " |\n"; continue; }
        int len = i - it->second;
        note = "entries " + to_string(it->second + 1) + ".." + to_string(i) + ", length " + to_string(len);
        if (len > best) { best = len; bl = it->second + 1; br = i; }
        cout << "| " << i << " | " << a[i - 1] << " | " << bal << " | " << it->second << " | " << note << " | " << best << " |\n";
    }
    cout << "\nThe longest stretch that adds up to zero is entries " << bl << ".." << br << ", length " << best << ".\n";
}
