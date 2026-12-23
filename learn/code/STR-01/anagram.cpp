// STR-01.02: anagrams.
#include <bits/stdc++.h>
using namespace std;

// [region same-counts]
// Two strings are anagrams exactly when every letter occurs equally often in both.
bool areAnagrams(const string& a, const string& b) {
    if (a.size() != b.size()) return false;
    array<int, 26> diff{};
    for (char c : a) ++diff[c - 'a'];
    for (char c : b) --diff[c - 'a'];
    return all_of(diff.begin(), diff.end(), [](int x) { return x == 0; });
}
// [endregion]

// [region group-key]
// Anagrams share one sorted form, so the sorted string is a key. Group words with equal keys.
map<string, vector<string>> groupAnagrams(const vector<string>& words) {
    map<string, vector<string>> groups;
    for (const string& w : words) {
        string key = w;
        sort(key.begin(), key.end());
        groups[key].push_back(w);
    }
    return groups;
}
// [endregion]

// [region deletions]
// Fewest characters to delete, from both strings together, so that the rest are anagrams of each other.
// For each letter the surplus on either side must go: the answer is the sum of |count in a - count in b|.
int deletionsToAnagram(const string& a, const string& b) {
    array<int, 26> diff{};
    for (char c : a) ++diff[c - 'a'];
    for (char c : b) --diff[c - 'a'];
    int total = 0;
    for (int x : diff) total += abs(x);
    return total;
}
// [endregion]

// [region window-anagrams]
// How many windows of `text` (length |pattern|) are anagrams of `pattern`? Keep the counts of the current window.
// Moving the window one step changes two cells: a letter enters on the right and one leaves on the left.
int countAnagramWindows(const string& text, const string& pattern) {
    int n = text.size(), m = pattern.size();
    if (m > n) return 0;
    array<int, 26> need{}, have{};
    for (char c : pattern) ++need[c - 'a'];
    int found = 0;
    for (int i = 0; i < n; ++i) {
        ++have[text[i] - 'a'];
        if (i >= m) --have[text[i - m] - 'a'];     // the letter that slid out
        if (i >= m - 1 && have == need) ++found;   // 26 comparisons per step
    }
    return found;
}
// [endregion]

int main() {
    assert(areAnagrams("listen", "silent") && !areAnagrams("rat", "car") && !areAnagrams("ab", "abc") && areAnagrams("", ""));
    cout << "| a | b | anagrams? | deletions |\n|---|---|:---:|---:|\n";
    for (auto [a, b] : vector<pair<string, string>>{{"listen", "silent"}, {"cabbage", "baggage"}, {"abc", "xyz"}, {"aab", "abb"}})
        cout << "| " << a << " | " << b << " | " << (areAnagrams(a, b) ? "yes" : "no") << " | " << deletionsToAnagram(a, b) << " |\n";
    assert(deletionsToAnagram("cabbage", "baggage") == 4 && deletionsToAnagram("abc", "xyz") == 6 && deletionsToAnagram("aab", "abb") == 2);

    vector<string> words = {"tea", "ate", "tan", "eat", "nat", "bat"};
    auto groups = groupAnagrams(words);
    cout << "\ngroups by sorted key:\n\n| key | words |\n|---|---|\n";
    for (auto& [key, list] : groups) {
        cout << "| " << key << " |";
        for (auto& w : list) cout << ' ' << w;
        cout << " |\n";
    }
    assert(groups.size() == 3 && groups["aet"].size() == 3);

    string text = "cbaebabacd", pattern = "abc";
    cout << "\ntext " << text << ", pattern " << pattern << "\n\n| window start | window | anagram? |\n|---:|---|:---:|\n";
    int total = 0;
    for (int i = 0; i + 3 <= (int)text.size(); ++i) {
        string w = text.substr(i, 3);
        bool ok = areAnagrams(w, pattern);
        total += ok;
        cout << "| " << i << " | " << w << " | " << (ok ? "yes" : "no") << " |\n";
    }
    cout << "\nanagram windows: " << total << "\n\n";
    assert(countAnagramWindows(text, pattern) == total && total == 2);

    mt19937 rng(3);
    for (int t = 0; t < 500; ++t) {
        string s(rng() % 14, 'a'), p(1 + rng() % 4, 'a');
        for (char& c : s) c = 'a' + rng() % 3;
        for (char& c : p) c = 'a' + rng() % 3;
        int slow = 0;
        for (int i = 0; i + (int)p.size() <= (int)s.size(); ++i) slow += areAnagrams(s.substr(i, p.size()), p);
        assert(countAnagramWindows(s, p) == slow);
    }
    cout << "window counting agrees with checking every window on 500 random cases\n\n";
    cout << "| text length n | pattern length m | rebuild each window | slide the window |\n|---:|---:|---:|---:|\n";
    for (long long n : {1000, 100000, 1000000}) {
        long long m = 1000;
        cout << "| " << n << " | " << m << " | " << (n - m + 1) * (m + 26) << " | " << n * 28 << " |\n";
    }
}
