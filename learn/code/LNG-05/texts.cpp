// LNG-05.06 Comparing characters and texts.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region texts]
    cout << boolalpha;
    cout << ('a' < 'b') << " " << ('a' < 'B') << "\n";
    cout << (string("apple") < string("banana")) << " " << (string("app") < string("apple")) << "\n";
    cout << (string("10") < string("9")) << " " << (10 < 9) << "\n";
    // [endregion]
}
