#include <bits/stdc++.h>
using namespace std;
int main() {
    vector<int> v = {3, 1, 3, 2, 3, 1, 2, 3, 1, 2, 3, 3, 2, 1, 3, 2};
    cout << "sorting with a <= comparator...\n";
    sort(v.begin(), v.end(), [](int a, int b) { return a <= b; });   // must be <, not <=
    cout << "done\n";
}
