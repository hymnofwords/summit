#include <bits/stdc++.h>
using namespace std;

// [region crashme]
int firstEven(const vector<int>& a) {
    const int* found = nullptr;
    for (const int& x : a)
        if (x % 2 == 0 && found == nullptr) found = &x;
    return *found;                      // crashes when no element is even
}

int main() {
    vector<int> a = {3, 5, 7};
    cout << "start\n";
    cout << firstEven(a) << "\n";
}
// [endregion]
