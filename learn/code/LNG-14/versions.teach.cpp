#include <bits/stdc++.h>
using namespace std;

vector<int> parse(const string& s) {
    vector<int> parts{0};
    for (char c : s) {
        if (c == '.') parts.push_back(0);
        else parts.back() = parts.back() * 10 + (c - '0');
    }
    return parts;
}

int main() {
    string a, b;
    cin >> a >> b;
    vector<int> x = parse(a), y = parse(b);
    cout << (x < y ? "<" : y < x ? ">" : "=") << "\n";
}
