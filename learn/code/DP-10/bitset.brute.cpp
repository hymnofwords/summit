#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, t;
    cin >> n >> t;
    vector<char> can(100001, 0);
    can[0] = 1;
    while (n--) {
        int x;
        cin >> x;
        for (int s = 100000; s >= x; --s) can[s] |= can[s - x];
    }
    int c = count(can.begin(), can.end(), 1);
    cout << (can[t] ? c : -c) << "\n";
}
