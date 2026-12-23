#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        set<int> s;
        for (int i = 0, v; i < n; ++i) { cin >> v; s.insert(v); }
        cout << s.size() << "\n";
    }
}
