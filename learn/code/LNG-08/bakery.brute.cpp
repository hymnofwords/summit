// LNG-08.03 Example 1 (brute): buys one unit at a time while pantry < need.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; cin >> n;
    long long total = 0;
    for (int i = 0; i < n; i++) {
        long long have, need, price;
        cin >> have >> need >> price;
        while (have < need) { total += price; have++; }
    }
    cout << total << "\n";
}
