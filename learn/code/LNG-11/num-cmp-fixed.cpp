#include <iostream>
#include <string>
using namespace std;

int main() {
    // [region fixed]
    string a = "9", b = "10";
    auto numLess = [](const string& x, const string& y) {
        if (x.size() != y.size()) return x.size() < y.size();
        return x < y;
    };
    cout << (numLess(b, a) ? a : b) << '\n';
    // [endregion]
}
