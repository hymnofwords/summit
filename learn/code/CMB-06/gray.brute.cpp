#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, s, g;
    cin >> n >> s >> g;
    vector<int> code{0};
    for (int b = 0; b < n; ++b)
        for (int i = (int)code.size() - 1; i >= 0; --i) code.push_back(code[i] | 1 << b);
    for (int x : code) cout << (x ^ s) << " ";
    cout << "\n";
    vector<int> all{0};
    for (int b = 0; b < 12; ++b)
        for (int i = (int)all.size() - 1; i >= 0; --i) all.push_back(all[i] | 1 << b);
    for (int i = 0; i < (int)all.size(); ++i)
        if (all[i] == g) cout << i << "\n";
}
