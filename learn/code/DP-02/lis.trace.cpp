#include <bits/stdc++.h>
using namespace std;
// tails list for a strictly increasing subsequence, card by card.
int main() {
    vector<int> x = {5, 2, 8, 6, 3, 6, 9, 7};
    vector<int> tails;
    printf("Sequence: 5 2 8 6 3 6 9 7. `tails[k]` is the smallest possible last value of an increasing subsequence with k + 1 numbers.\n\n| number | where it goes (lower_bound) | tails after | length so far |\n|:---:|:---|:---|:---:|\n");
    for (int v : x) {
        size_t k = lower_bound(tails.begin(), tails.end(), v) - tails.begin();
        string what = k == tails.size() ? "after the end: the list grows" : "replaces tails[" + to_string(k) + "] = " + to_string(tails[k]);
        if (k == tails.size()) tails.push_back(v); else tails[k] = v;
        string t;
        for (size_t i = 0; i < tails.size(); ++i) t += (i ? " " : "") + to_string(tails[i]);
        printf("| %d | %s | %s | %zu |\n", v, what.c_str(), t.c_str(), tails.size());
    }
    printf("\nThe longest increasing subsequence has %zu numbers. The final list `2 3 6 7` happens to be a real subsequence of this input, but that is luck: it is only a record of the smallest endings. For the input 2 5 3 1 the list ends as `1 3`, and in the input the 1 comes after the 3.\n", tails.size());
}
