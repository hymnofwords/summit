#include <bits/stdc++.h>
using namespace std;

const int MAXV = 1'000'000;
bool seen[MAXV + 1];

int main() {
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<int> a(n);
        for (int& x : a) cin >> x;
        int distinct = 0;
        for (int v : a) if (!seen[v]) { seen[v] = true; ++distinct; }
        for (int v : a) seen[v] = false;
        cout << distinct << "\n";
    }
}
