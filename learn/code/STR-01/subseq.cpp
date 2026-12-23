// STR-01.04: substrings versus subsequences.
#include <bits/stdc++.h>
using namespace std;

// [region is-subsequence]
// Is t a subsequence of s? Walk through s once, and advance in t each time the current letter of t appears.
// Matching each letter of t as early as possible never hurts the rest.
bool isSubsequence(const string& t, const string& s) {
    size_t k = 0;
    for (char c : s)
        if (k < t.size() && c == t[k]) ++k;
    return k == t.size();
}
// [endregion]

// [region count-occurrences]
// How many times does `pattern` occur in `text` as a substring? Overlapping occurrences count.
// Try every start position and compare: about n * m steps in the worst case.
int countOccurrences(const string& text, const string& pattern) {
    int count = 0;
    for (size_t start = 0; start + pattern.size() <= text.size(); ++start)
        if (text.compare(start, pattern.size(), pattern) == 0) ++count;
    return count;
}
// [endregion]

// [region count-abc]
// How many subsequences of s spell "abc"? There are up to 2^n subsequences, but the count needs one pass.
// Keep: how many "a" so far, how many "ab" so far, how many "abc" so far. A new letter extends what came before.
long long countAbc(const string& s) {
    long long a = 0, ab = 0, abc = 0;
    for (char c : s) {
        if (c == 'c') abc += ab;                     // every "ab" so far can take this c
        else if (c == 'b') ab += a;                  // every "a" so far can take this b
        else if (c == 'a') ++a;                      // a new start
    }
    return abc;
}
// [endregion]

// [region distinct-substrings]
// For short strings: put every substring in a set and count. There are n(n+1)/2 substrings, each up to n long.
int distinctSubstrings(const string& s) {
    set<string> seen;
    for (size_t i = 0; i < s.size(); ++i)
        for (size_t len = 1; i + len <= s.size(); ++len) seen.insert(s.substr(i, len));
    return seen.size();
}
// [endregion]

static long long bruteAbc(const string& s) {
    int n = s.size();
    long long count = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
        string t;
        for (int i = 0; i < n; ++i) if (mask >> i & 1) t += s[i];
        count += t == "abc";
    }
    return count;
}

int main() {
    string s = "abcab";
    cout << "string " << s << "\n\n| kind | how many | examples |\n|---|---:|---|\n";
    cout << "| substrings (by position) | " << s.size() * (s.size() + 1) / 2 << " | ab, bca, abcab |\n";
    cout << "| distinct substrings | " << distinctSubstrings(s) << " | ab appears twice, counted once |\n";
    cout << "| subsequences (by position) | " << (1 << s.size()) << " | ac, aab, abb |\n\n";
    assert(distinctSubstrings("abcab") == 12 && distinctSubstrings("aaa") == 3 && distinctSubstrings("") == 0);

    assert(isSubsequence("ace", "abcde") && !isSubsequence("aec", "abcde") && isSubsequence("", "x") && !isSubsequence("a", ""));
    assert(countOccurrences("aaaa", "aa") == 3 && countOccurrences("abcab", "ab") == 2 && countOccurrences("ab", "abc") == 0);
    assert(countAbc("aabbcc") == 8 && countAbc("abc") == 1 && countAbc("cba") == 0);
    cout << "| t | s | t is a subsequence of s? | t is a substring of s? |\n|---|---|:---:|:---:|\n";
    for (auto [t, str] : vector<pair<string, string>>{{"ace", "abcde"}, {"cde", "abcde"}, {"aec", "abcde"}, {"bd", "abcde"}})
        cout << "| " << t << " | " << str << " | " << (isSubsequence(t, str) ? "yes" : "no") << " | " << (str.find(t) != string::npos ? "yes" : "no") << " |\n";

    mt19937 rng(11);
    for (int t = 0; t < 400; ++t) {
        string x(rng() % 12, 'a');
        for (char& c : x) c = 'a' + rng() % 3;
        assert(countAbc(x) == bruteAbc(x));
    }
    cout << "\nthe one-pass count of abc agrees with listing all subsequences on 400 random strings\n\n";
    cout << "| n | substrings n(n+1)/2 | subsequences 2^n |\n|---:|---:|---:|\n";
    for (int n : {5, 10, 20, 30}) cout << "| " << n << " | " << (long long)n * (n + 1) / 2 << " | " << (1LL << n) << " |\n";
}
