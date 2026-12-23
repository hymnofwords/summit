// join: n strings. Print the lexicographically smallest string made by joining them all in some order.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<string> parts(n);
    for (auto& p : parts) cin >> p;
    sort(parts.begin(), parts.end(), [](const string& x, const string& y) { return x + y < y + x; });
    string result;
    for (auto& p : parts) result += p;
    puts(result.c_str());
}
