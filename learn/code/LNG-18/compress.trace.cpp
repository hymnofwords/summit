#include <bits/stdc++.h>
using namespace std;
int main() {
    vector<int> a = {500, 30, 500, 7, 90000, 30};
    vector<int> d = a;
    sort(d.begin(), d.end());
    cout << "Sorted copy: ";
    for (int v : d) cout << v << " ";
    d.erase(unique(d.begin(), d.end()), d.end());
    cout << "\n\nAfter unique: ";
    for (int v : d) cout << v << " ";
    cout << "\n\n| position | value | lower_bound index = rank |\n|---:|---:|---:|\n";
    for (size_t i = 0; i < a.size(); ++i)
        cout << "| " << i << " | " << a[i] << " | " << lower_bound(d.begin(), d.end(), a[i]) - d.begin() << " |\n";
}
