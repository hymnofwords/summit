// Which hand-made case exposes which bug? Five solutions to "second largest distinct value".
#include <bits/stdc++.h>
using namespace std;

// Every solution returns the value, or "none" when there are fewer than two distinct values.
using Solution = function<string(const vector<int>&)>;

// [region second-largest-good]
string secondLargest(const vector<int>& a) {
    set<int> distinct(a.begin(), a.end());
    if (distinct.size() < 2) return "none";
    return to_string(*next(distinct.rbegin()));
}
// [endregion]

// [region second-largest-bugs]
string bugZeroStart(const vector<int>& a) {            // starts both values at 0
    int best = 0, second = 0;
    for (int x : a) {
        if (x > best) { second = best; best = x; }
        else if (x > second && x < best) second = x;
    }
    return second == 0 ? "none" : to_string(second);
}

string bugDuplicates(const vector<int>& a) {           // counts a repeated maximum as the second value
    int best = INT_MIN, second = INT_MIN;
    for (int x : a) {
        if (x > best) { second = best; best = x; }
        else if (x > second) second = x;               // should also demand x < best
    }
    return second == INT_MIN ? "none" : to_string(second);
}

string bugSortIndex(const vector<int>& v) {            // sorts, then reads the second from the end
    vector<int> a = v;
    sort(a.begin(), a.end());
    int i = (int)a.size() - 2;
    while (i >= 0 && a[i] == a.back()) --i;
    return to_string(a.at(i));                         // i is -1 or less when nothing is left
}

string bugSentinel(const vector<int>& a) {             // uses INT_MIN to mean "not found yet"
    int best = INT_MIN, second = INT_MIN;
    for (int x : a) {
        if (x > best) { second = best; best = x; }
        else if (x > second && x < best) second = x;
    }
    return second == INT_MIN ? "none" : to_string(second);
}
// [endregion]

int main() {
    vector<pair<string, Solution>> versions = {
        {"zero start", bugZeroStart}, {"duplicates", bugDuplicates},
        {"sort index", bugSortIndex}, {"sentinel", bugSentinel}};
    vector<pair<string, vector<int>>> cases = {
        {"sample 3 1 4 1 5", {3, 1, 4, 1, 5}},
        {"one number", {7}},
        {"two equal numbers", {5, 5}},
        {"all negative", {-3, -1, -2}},
        {"repeated maximum", {9, 9, 8}},
        {"two numbers", {1, 2}},
        {"zeros", {0, 0, 0, 1}},
        {"smallest int", {INT_MIN, 5}}};
    cout << "| case | right answer |";
    for (auto& v : versions) cout << " " << v.first << " |";
    cout << "\n|---|---|";
    for (size_t i = 0; i < versions.size(); ++i) cout << "---|";
    cout << "\n";
    vector<int> caught(versions.size(), 0);
    for (auto& c : cases) {
        string right = secondLargest(c.second);
        cout << "| " << c.first << " | " << right << " |";
        for (size_t k = 0; k < versions.size(); ++k) {
            string got;
            try { got = versions[k].second(c.second); }
            catch (const out_of_range&) { got = "crash"; }
            bool ok = got == right;
            if (!ok) ++caught[k];
            cout << " " << (ok ? "ok" : "**" + got + "**") << " |";
        }
        cout << "\n";
    }
    cout << "\nCases that caught each bug:";
    for (size_t k = 0; k < versions.size(); ++k) cout << " " << versions[k].first << " " << caught[k] << (k + 1 < versions.size() ? "," : ".");
    cout << "\n";
}
