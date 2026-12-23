#include <iostream>
#include <string>
using namespace std;

int main() {
    // [region append]
    string out;
    out.reserve(5);
    for (char c : {'h', 'e', 'l', 'l', 'o'}) {
        out += c;  // amortised O(1) append
    }
    cout << out << '\n';
    // [endregion]
}
