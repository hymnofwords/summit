#include <bits/stdc++.h>
using namespace std;

int main() {
    long long d, m, y, code[2];
    for (auto& c : code) { cin >> d >> m >> y; c = y * 10000 + m * 100 + d; }
    cout << (code[0] < code[1] ? "first" : code[0] > code[1] ? "second" : "same") << "\n";
}
