#include <bits/stdc++.h>
using namespace std;
// Array 4 2 5 3 8 6 7 with D = 3: the two deques and the window.
int main() {
    vector<long long> a = {4, 2, 5, 3, 8, 6, 7};
    long long D = 3;
    deque<int> mx, mn;
    int l = 0, best = 0;
    cout << "| r | a[r] | max-deque (values) | min-deque (values) | window | range | action |\n|---:|---:|---|---|---|---:|---|\n";
    for (int r = 0; r < (int)a.size(); ++r) {
        while (!mx.empty() && a[mx.back()] <= a[r]) mx.pop_back();
        mx.push_back(r);
        while (!mn.empty() && a[mn.back()] >= a[r]) mn.pop_back();
        mn.push_back(r);
        string act = "keep";
        while (a[mx.front()] - a[mn.front()] > D) {
            act = "too wide, l moves";
            ++l;
            if (mx.front() < l) mx.pop_front();
            if (mn.front() < l) mn.pop_front();
        }
        auto show = [&](deque<int>& q) { string s; for (int i : q) s += (s.empty() ? "" : " ") + to_string(a[i]); return s; };
        string win = "[";
        for (int i = l; i <= r; ++i) win += (i > l ? " " : "") + to_string(a[i]);
        win += "]";
        best = max(best, r - l + 1);
        cout << "| " << r << " | " << a[r] << " | " << show(mx) << " | " << show(mn) << " | " << win << " | " << a[mx.front()] - a[mn.front()] << " | " << act << " |\n";
    }
    cout << "\nThe longest calm stretch has length " << best << ".\n";
}
