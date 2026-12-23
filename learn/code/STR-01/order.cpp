// STR-01.06: dictionary order.
#include <bits/stdc++.h>
using namespace std;

// [region compare-strings]
// Dictionary (lexicographic) order by hand: find the first position where the strings differ.
// If one string ends first, it is the smaller one (a prefix comes before its extensions).
// Returns -1, 0 or +1.
int compareStrings(const string& a, const string& b) {
    size_t n = min(a.size(), b.size());
    for (size_t i = 0; i < n; ++i)
        if (a[i] != b[i]) return a[i] < b[i] ? -1 : 1;
    if (a.size() == b.size()) return 0;
    return a.size() < b.size() ? -1 : 1;
}
// [endregion]

// [region smallest-join]
// Join all the strings in some order so the result is the lexicographically smallest.
// Plain sorting is wrong: "b" before "ba" gives "bba", but "ba" before "b" gives "bab", which is smaller.
// Right rule: x goes before y when x + y < y + x.
string smallestJoin(vector<string> parts) {
    sort(parts.begin(), parts.end(), [](const string& x, const string& y) { return x + y < y + x; });
    string result;
    for (const string& p : parts) result += p;
    return result;
}
// [endregion]

// [region smallest-rotation]
// Smallest rotation of s (shift letters from the front to the back). Try every start: n rotations of n letters.
string smallestRotation(const string& s) {
    string best = s;
    for (size_t i = 1; i < s.size(); ++i) best = min(best, s.substr(i) + s.substr(0, i));
    return best;
}
// [endregion]

static string bruteJoin(vector<string> parts) {
    sort(parts.begin(), parts.end());
    string best;
    bool first = true;
    do {
        string t;
        for (auto& p : parts) t += p;
        if (first || t < best) { best = t; first = false; }
    } while (next_permutation(parts.begin(), parts.end()));
    return best;
}

int main() {
    cout << "| a | b | compare | std::string says |\n|---|---|:---:|:---:|\n";
    for (auto [a, b] : vector<pair<string, string>>{{"apple", "apply"}, {"ab", "abc"}, {"b", "abc"}, {"Zebra", "apple"}, {"10", "9"}, {"same", "same"}}) {
        int c = compareStrings(a, b);
        int lib = a < b ? -1 : a > b ? 1 : 0;
        assert(c == lib);
        cout << "| " << a << " | " << b << " | " << c << " | " << lib << " |\n";
    }
    cout << "\n";
    vector<string> words = {"b", "ba", "a", "ab"};
    cout << "parts b ba a ab\n\n| order rule | result |\n|---|---|\n";
    vector<string> plain = words;
    sort(plain.begin(), plain.end());
    string plainJoin;
    for (auto& p : plain) plainJoin += p;
    cout << "| plain sort | " << plainJoin << " |\n| x + y < y + x | " << smallestJoin(words) << " |\n| best over all orders | " << bruteJoin(words) << " |\n\n";
    assert(smallestJoin(words) == bruteJoin(words) && plainJoin != smallestJoin(words));
    assert(smallestJoin({"3", "30", "34", "5", "9"}) == "3033459" && smallestJoin({}) == "" && smallestJoin({"x"}) == "x");

    vector<string> nums = {"9", "10", "100", "85", "7"};
    vector<string> asText = nums;
    sort(asText.begin(), asText.end());
    cout << "numbers as text, sorted: ";
    for (auto& x : asText) cout << x << ' ';
    cout << "\nnumbers as numbers, sorted: 7 9 10 85 100\n\n";
    assert(asText == vector<string>({"10", "100", "7", "85", "9"}));

    assert(smallestRotation("cabab") == "ababc" && smallestRotation("a") == "a" && smallestRotation("") == "");
    mt19937 rng(31);
    for (int t = 0; t < 600; ++t) {
        vector<string> parts(1 + rng() % 5);
        for (auto& p : parts) { p.assign(1 + rng() % 3, 'a'); for (char& c : p) c = 'a' + rng() % 2; }
        assert(smallestJoin(parts) == bruteJoin(parts));
    }
    cout << "the x + y < y + x rule matches a search over all orders on 600 random cases\n";
}
