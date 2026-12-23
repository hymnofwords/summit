#include <iostream>
#include <string>
using namespace std;

int main() {
    // [region fixed]
    string s = "algorithm";
    int L = 2, R = 5;
    cout << s.substr(L, R - L + 1) << '\n';  // pos=2, len=4 -> "gori"
    // [endregion]
}
