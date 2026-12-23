#include <bits/stdc++.h>
using namespace std;
int main() {
    set<int> s = {10, 20, 30};
    auto it = s.lower_bound(5);               // the smallest element, begin()
    cout << "lower_bound(5) is the first element: " << (it == s.begin()) << "\n";
    cout << "asking for the element before it...\n";
    cout << *prev(it) << "\n";                // prev(begin()) is not allowed
}
