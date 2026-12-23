// Check: keep the words of the input and print them from a list in the new order.
#include <bits/stdc++.h>
using namespace std;
int main() {
    vector<string> w(3);
    for (auto& x : w) cin >> x;
    cout << w[1] << " " << w[2] << " " << w[0] << "\n";
}
