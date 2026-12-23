#include <bits/stdc++.h>
using namespace std;
int main() {
    set<int> s = {10, 20, 30};
    auto it = s.lower_bound(99);              // nothing is >= 99, so this is end()
    cout << "lower_bound(99) is end(): " << (it == s.end()) << "\n";
    cout << "reading it anyway...\n";
    cout << *it << "\n";
}
