#include <array>
#include <iostream>
#include <string>
#include <tuple>
using namespace std;

int main() {
    array<int, 3> a[4] = {{2, 1, 4}, {2, 1, 3}, {1, 5, 3}, {2, 1, 4}};
    array<int, 3> b[4] = {{2, 1, 3}, {2, 2, 0}, {2, 1, 3}, {2, 1, 4}};
    cout << "| a | b | field 1 | field 2 | field 3 | a < b? |\n|---|---|---|---|---|---|\n";
    for (int k = 0; k < 4; ++k) {
        auto show = [](const array<int, 3>& t) { return "(" + to_string(t[0]) + ", " + to_string(t[1]) + ", " + to_string(t[2]) + ")"; };
        cout << "| " << show(a[k]) << " | " << show(b[k]) << " | ";
        bool decided = false;
        for (int i = 0; i < 3; ++i) {
            if (decided) cout << "not read | ";
            else if (a[k][i] == b[k][i]) cout << "equal | ";
            else { cout << a[k][i] << (a[k][i] < b[k][i] ? " < " : " > ") << b[k][i] << " | "; decided = true; }
        }
        cout << (a[k] < b[k] ? "yes" : "no") << " |\n";
    }
}
