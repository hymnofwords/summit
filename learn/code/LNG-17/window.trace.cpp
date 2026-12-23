#include <bits/stdc++.h>
using namespace std;

int main() {
    vector<int> a = {4, 9, 4, 1, 7, 1};
    int k = 3;
    multiset<int> w;
    cout << "| step | new number | leaves | window | max − min |\n|---:|---:|---:|---|---:|\n";
    for (int i = 0; i < (int)a.size(); ++i) {
        w.insert(a[i]);
        string leaves = "–";
        if (i >= k) { leaves = to_string(a[i - k]); w.erase(w.find(a[i - k])); }
        string content;
        for (int x : w) content += (content.empty() ? "" : " ") + to_string(x);
        string spread = i >= k - 1 ? to_string(*w.rbegin() - *w.begin()) : "–";
        cout << "| " << i + 1 << " | " << a[i] << " | " << leaves << " | " << content << " | " << spread << " |\n";
    }
}
