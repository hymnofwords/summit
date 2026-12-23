#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> v(n);
    iota(v.begin(), v.end(), 1);
    string out;
    while (v.size() > 1) {
        out += to_string(v[0]) + " ";
        v.erase(v.begin());
        int c = v[0];
        v.erase(v.begin());
        v.push_back(c);
    }
    cout << out << v[0] << "\n";
}
