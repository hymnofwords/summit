#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    for (int x : a) {
        int c = 0;
        for (int y : a) c += (x & y) == 0;
        cout << c << " ";
    }
    cout << "\n";
}
