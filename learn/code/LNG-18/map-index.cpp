#include <bits/stdc++.h>
using namespace std;
int main() {
    map<string, int> stock = {{"apple", 4}, {"pear", 0}};
    cout << "before: " << stock.size() << " items\n";
    for (string name : {"apple", "plum", "fig", "pear"})
        if (stock[name] > 0) cout << name << " is in stock\n";    // looks harmless
    cout << "after checking: " << stock.size() << " items\n";
    for (auto& [name, n] : stock) cout << name << " " << n << "\n";
}
