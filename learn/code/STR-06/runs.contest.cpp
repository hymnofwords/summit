#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
// [region snippet]
// all runs (maximal repetitions) found from Lyndon roots, for both letter orders
vector<array<int, 3>> allRuns(const string& s) {
    int n = s.size();
    set<array<int, 3>> found;                                   // first index, last index, period
    for (int order : {1, -1}) {
        string t = s;
        if (order < 0)
            for (char& c : t) c = 'a' + 'z' - c;                // reversed alphabet
        vector<string_view> suffix(n);
        for (int i = 0; i < n; ++i) suffix[i] = string_view(t).substr(i);
        vector<int> stack;
        for (int i = n - 1; i >= 0; --i) {                      // next position with a smaller suffix
            while (!stack.empty() && suffix[stack.back()] > suffix[i]) stack.pop_back();
            int p = (stack.empty() ? n : stack.back()) - i;     // longest Lyndon word starting at i
            stack.push_back(i);
            int l = i, r = i + p;
            while (l > 0 && s[l - 1] == s[l - 1 + p]) --l;      // extend the period both ways
            while (r < n && s[r] == s[r - p]) ++r;
            if (r - l >= 2 * p) found.insert({l, r - 1, p});
        }
    }
    return {found.begin(), found.end()};
}
// [endregion]
int main() {
    string s;
    cin >> s;
    auto v = allRuns(s);
    cout << v.size() << "\n";
    for (auto [l, r, p] : v) cout << l << " " << r << " " << p << "\n";
}
