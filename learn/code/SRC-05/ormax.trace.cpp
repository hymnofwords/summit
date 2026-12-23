#include <bits/stdc++.h>
using namespace std;
// The OR of a[i..j] for growing j never loses a bit. For each start i: where does it change?
int main() {
    vector<int> a = {5, 1, 4, 2, 2, 0, 4, 3, 1, 2};
    int n = (int)a.size();
    cout << "| start i | a[i] | OR of a[i..j] as j grows (value at each change) | number of changes |\n|---:|---:|---|---:|\n";
    for (int i = 0; i < n; ++i) {
        int cur = 0, changes = 0;
        string text;
        for (int j = i; j < n; ++j) {
            int next = cur | a[j];
            if (next != cur) { text += (text.empty() ? "" : ", ") + string("j=") + to_string(j) + ": " + to_string(next); ++changes; }
            cur = next;
        }
        if (text.empty()) text = "stays 0";
        cout << "| " << i << " | " << a[i] << " | " << text << " | " << changes << " |\n";
    }
}
