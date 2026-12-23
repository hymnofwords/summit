// demo: comparing numeric strings lexicographically says "9" > "10"!
#include <iostream>
#include <string>
using namespace std;

int main() {
    // [region bug]
    string a = "9", b = "10";
    cout << (a > b ? a : b) << '\n';
    // [endregion]
}
