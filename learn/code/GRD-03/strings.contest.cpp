#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// lexicographically smallest subsequence of length k
string smallest(const string& s, int k) {
    string stack;
    int drop = s.size() - k;                             // characters we may still throw away
    for (char c : s) {
        while (!stack.empty() && drop > 0 && stack.back() > c) stack.pop_back(), --drop;
        stack.push_back(c);
    }
    return stack.substr(0, k);
}
// [endregion]
int main() {
    string s;
    int k;
    cin >> s >> k;
    cout << smallest(s, k) << "\n";
}
