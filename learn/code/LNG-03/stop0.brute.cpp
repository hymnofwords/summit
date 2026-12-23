#include <bits/stdc++.h>
using namespace std;
int main() {
    vector<int> v; int x;
    while (cin >> x) v.push_back(x);
    for (size_t i = 0; i + 1 < v.size(); i += 2) {
        if (abs(v[i]) + abs(v[i + 1]) == 0) break;
        cout << "Match " << i / 2 + 1 << ": " << v[i] + v[i + 1] << "\n";
    }
}
