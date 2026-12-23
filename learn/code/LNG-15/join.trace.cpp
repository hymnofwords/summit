#include <iostream>
#include <string>
#include <utility>
#include <vector>
using namespace std;

int main() {
    cout << "| a | b | a + b | b + a | which goes first? |\n|---|---|---|---|---|\n";
    for (auto [a, b] : vector<pair<string, string>>{{"9", "5"}, {"3", "30"}, {"34", "3"}, {"12", "121"}, {"7", "77"}})
        cout << "| `" << a << "` | `" << b << "` | " << a + b << " | " << b + a << " | "
             << (a + b > b + a ? "`" + a + "`" : b + a > a + b ? "`" + b + "`" : "no matter") << " |\n";
}
