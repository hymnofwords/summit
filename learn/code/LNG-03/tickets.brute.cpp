// Slow check: add the tickets one by one, then count the change coin by coin.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int a, c, pa, pc, paid;
    cin >> a >> c >> pa >> pc >> paid;
    int total = 0, change = 0;
    for (int i = 0; i < a; i++) total += pa;
    for (int i = 0; i < c; i++) total += pc;
    while (total + change < paid) change++;
    cout << total << " " << change << "\n";
}
