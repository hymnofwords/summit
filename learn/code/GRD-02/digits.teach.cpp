// digits: a string s of n digits and a number k with 0 <= k < n. Delete exactly k characters so that what is left is the smallest string in
// dictionary order. Print it (leading zeros stay).
#include <bits/stdc++.h>
using namespace std;

// [region solve]
// Keep a stack of the kept characters. A new character that is smaller than the top makes the string smaller if the top is deleted
// (the smaller character moves one place to the left). Delete while we still may.
string smallestAfterDeleting(const string& s, int k) {
    string keep;
    for (char c : s) {
        while (k > 0 && !keep.empty() && keep.back() > c) { keep.pop_back(); --k; }
        keep.push_back(c);
    }
    keep.resize(keep.size() - k);                            // deletions left over: the tail of a non-decreasing string is the biggest part
    return keep;
}
// [endregion]

int main() {
    string s;
    int k;
    cin >> s >> k;
    cout << smallestAfterDeleting(s, k) << "\n";
}
