#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    for (int x : a) {
        set<int> smaller;
        for (int y : a) if (y < x) smaller.insert(y);
        cout << smaller.size() << " ";
    }
    cout << "\n";
}
