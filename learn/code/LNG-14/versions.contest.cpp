#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    vector<int> v[2];
    for (auto& p : v) {
        cin >> s;
        stringstream in(s);
        for (string part; getline(in, part, '.'); ) p.push_back(stoi(part));
    }
    auto c = v[0] <=> v[1];
    cout << (c < 0 ? "<" : c > 0 ? ">" : "=") << "\n";
}
