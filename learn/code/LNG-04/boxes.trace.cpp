// LNG-04.01 Trace: the contents of the boxes after every line, for a failed and a working exchange.
#include <bits/stdc++.h>
using namespace std;

int main() {
    auto row = [](const string& line, const string& a, const string& b, const string& c) {
        cout << "| `" << line << "` | " << a << " | " << b << " | " << c << " |\n";
    };
    cout << "| Line | left | right | spare |\n|---|---:|---:|---:|\n";
    int left = 4; row("int left = 4;", to_string(left), "", "");
    int right = 9; row("int right = 9;", to_string(left), to_string(right), "");
    left = right; row("left = right;", to_string(left), to_string(right), "");
    right = left; row("right = left;", to_string(left), to_string(right), "");
    cout << "\n";
    left = 4; right = 9;
    cout << "| Line | left | right | spare |\n|---|---:|---:|---:|\n";
    row("int left = 4, right = 9;", to_string(left), to_string(right), "");
    int spare = left; row("int spare = left;", to_string(left), to_string(right), to_string(spare));
    left = right; row("left = right;", to_string(left), to_string(right), to_string(spare));
    right = spare; row("right = spare;", to_string(left), to_string(right), to_string(spare));
}
