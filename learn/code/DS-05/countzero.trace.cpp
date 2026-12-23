#include <bits/stdc++.h>
using namespace std;
// Entries 2 -1 -1 2 -2 0: how many earlier moments had the same balance.
int main() {
    vector<long long> a = {2, -1, -1, 2, -2, 0};
    map<long long, long long> seen;
    seen[0] = 1;
    long long bal = 0, count = 0;
    cout << "| moment i | entry | balance | earlier moments with this balance | stretches added | total |\n|---:|---:|---:|---:|---:|---:|\n";
    for (int i = 1; i <= (int)a.size(); ++i) {
        bal += a[i - 1];
        long long add = seen[bal];
        count += add;
        ++seen[bal];
        cout << "| " << i << " | " << a[i - 1] << " | " << bal << " | " << add << " | +" << add << " | " << count << " |\n";
    }
    cout << "\nThere are " << count << " stretches that add up to zero.\n";
}
