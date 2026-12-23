// demo: returning a string_view to a destroyed local std::string (UB!)
#include <iostream>
#include <string>
#include <string_view>
using namespace std;

// [region bug]
string_view badSlice() {
    string local = "summit_contest";
    return string_view(local).substr(0, 6);  // local dies on return!
}
// [endregion]

int main() {
    // Do NOT read badSlice() in UB checks; compile-only diagnostic demo.
    (void)&badSlice;
    cout << "compiled dangling string_view demo\n";
}
