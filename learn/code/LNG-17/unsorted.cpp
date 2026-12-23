#include <bits/stdc++.h>
using namespace std;
int main() {
    vector<int> v = {5, 1, 4, 2, 3};
    cout << "searching in an unsorted vector\n" << flush;
    auto it = lower_bound(v.begin(), v.end(), 4);
    cout << it - v.begin() << "\n";
}
