// LNG-08.05: unsigned underflow when subtracting k > v.size().
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region underflow]
    vector<int> v = {10, 20, 30};
    int k = 5;
    cout << "unsigned v.size() - k = " << (v.size() - k) << "\n";
    int n = (int)v.size();
    cout << "signed   n - k        = " << (n - k) << "\n";
    // [endregion]
}
