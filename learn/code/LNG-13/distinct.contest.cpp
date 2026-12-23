#include <bits/stdc++.h>
using namespace std;

int lastTest[1'000'001];     // which test saw this value last

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    for (int id = 1; id <= t; ++id) {
        int n, distinct = 0;
        cin >> n;
        for (int i = 0, v; i < n; ++i) {
            cin >> v;
            if (lastTest[v] != id) { lastTest[v] = id; ++distinct; }
        }
        cout << distinct << "\n";
    }
}
