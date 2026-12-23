// bylength: n words. Print them grouped by length, shortest group first. Inside a group keep the input order.
#include <bits/stdc++.h>
using namespace std;

// [region solve]
vector<string> groupByLength(vector<string> words) {          // by value: the caller's vector is moved in
    size_t longest = 0;
    for (const auto& w : words) longest = max(longest, w.size());
    vector<vector<string>> bucket(longest + 1);
    for (auto& w : words) bucket[w.size()].push_back(std::move(w));   // hand the string over instead of copying it
    vector<string> result;
    result.reserve(words.size());
    for (auto& b : bucket)
        for (auto& w : b) result.push_back(std::move(w));
    return result;                                                    // a local result is moved out, not copied
}
// [endregion]

int main() {
    int n;
    scanf("%d", &n);
    vector<string> words(n);
    for (auto& w : words) {
        char buf[64];
        scanf("%63s", buf);
        w = buf;
    }
    for (const auto& w : groupByLength(std::move(words))) puts(w.c_str());
}
