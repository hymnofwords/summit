// demo: substr(pos, len) takes LENGTH, NOT end index!
#include <iostream>
#include <string>
using namespace std;

int main() {
    // [region bug]
    string s = "algorithm";
    // Author wanted indices [2..5] = "gori" (length 4), wrote (2, 5) instead!
    cout << s.substr(2, 5) << '\n';
    // [endregion]
}
