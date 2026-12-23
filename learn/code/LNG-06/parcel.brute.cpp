// LNG-06.01 Check: walks through a table of classes and takes the first one that is heavy enough.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int w; cin >> w;
    vector<pair<int, string>> classes = {{2000, "4.50"}, {10000, "7.90"}, {30000, "15.00"}};
    for (auto& [limit, price] : classes)
        if (w <= limit) { cout << price << "\n"; return 0; }
    cout << "REFUSED\n";
}
