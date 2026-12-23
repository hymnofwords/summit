#include <bits/stdc++.h>
using namespace std;
// Values 5 1 4 4 1 5: prefix XOR, and every pair of equal prefix values is a stretch with XOR zero.
int main() {
    vector<int> a = {5, 1, 4, 4, 1, 5};
    vector<int> p(a.size() + 1, 0);
    for (size_t i = 0; i < a.size(); ++i) p[i + 1] = p[i] ^ a[i];
    map<int, int> seen;
    seen[0] = 1;
    int count = 0;
    cout << "| moment i | value | prefix XOR | earlier moments with this value | stretches added | total |\n|---:|---:|---:|---:|---:|---:|\n";
    cout << "| 0 | - | 0 | - | - | 0 |\n";
    for (size_t i = 1; i <= a.size(); ++i) {
        int add = seen[p[i]];
        count += add;
        ++seen[p[i]];
        cout << "| " << i << " | " << a[i - 1] << " | " << p[i] << " | " << add << " | +" << add << " | " << count << " |\n";
    }
    cout << "\nStretches with XOR zero: " << count << ".\n";
}
