// STR-01.03: palindromes - check, repair, extend.
#include <bits/stdc++.h>
using namespace std;

// [region is-palindrome]
// Compare the two ends and move inwards. Stop at the middle: no need to check each pair twice.
bool isPalindrome(const string& s) {
    for (int i = 0, j = (int)s.size() - 1; i < j; ++i, --j)
        if (s[i] != s[j]) return false;
    return true;
}
// [endregion]

// [region changes]
// Fewest single-letter changes that turn s into a palindrome: one change for each mismatched pair of positions
// (i, n-1-i), because changing either letter to match the other fixes that pair and touches no other pair.
int changesToPalindrome(const string& s) {
    int changes = 0;
    for (int i = 0, j = (int)s.size() - 1; i < j; ++i, --j)
        if (s[i] != s[j]) ++changes;
    return changes;
}
// [endregion]

// [region shortest-by-appending]
// The shortest palindrome that starts with s, made by adding letters to the END only.
// Find the longest suffix of s that is already a palindrome. Everything before it must be mirrored after s.
string appendToPalindrome(const string& s) {
    int n = s.size();
    for (int start = 0; start < n; ++start) {
        string suffix = s.substr(start);
        if (isPalindrome(suffix)) {
            string prefix = s.substr(0, start);
            reverse(prefix.begin(), prefix.end());
            return s + prefix;
        }
    }
    return s;                                        // only for the empty string
}
// [endregion]

// [region letters-only]
// Palindrome test that skips everything that is not a letter and ignores capitals: two indexes, each moving
// past characters that do not count.
bool isPhrasePalindrome(const string& s) {
    int i = 0, j = (int)s.size() - 1;
    while (i < j) {
        if (!isalpha((unsigned char)s[i])) { ++i; continue; }
        if (!isalpha((unsigned char)s[j])) { --j; continue; }
        if (tolower((unsigned char)s[i]) != tolower((unsigned char)s[j])) return false;
        ++i; --j;
    }
    return true;
}
// [endregion]

static int bruteChanges(const string& s) {
    int n = s.size(), best = INT_MAX;
    for (int mask = 0; mask < (1 << n); ++mask) {     // choose which positions to change, to a letter of the string
        string t = s;
        for (int i = 0; i < n; ++i) if (mask >> i & 1) t[i] = (t[i] == 'a' ? 'b' : 'a');
        if (isPalindrome(t)) best = min(best, __builtin_popcount(mask));
    }
    return best;
}

int main() {
    cout << "| string | palindrome? | changes | shortest by appending |\n|---|:---:|---:|---|\n";
    for (string s : {"level", "abca", "abcd", "aab", "a", "abcba", "racecars"})
        cout << "| " << s << " | " << (isPalindrome(s) ? "yes" : "no") << " | " << changesToPalindrome(s) << " | " << appendToPalindrome(s) << " |\n";
    assert(isPalindrome("") && isPalindrome("x") && isPalindrome("abba") && !isPalindrome("abca"));
    assert(changesToPalindrome("abcd") == 2 && changesToPalindrome("abcba") == 0 && changesToPalindrome("abca") == 1);
    assert(appendToPalindrome("aab") == "aabaa" && appendToPalindrome("abcd") == "abcdcba" && appendToPalindrome("level") == "level");
    assert(isPhrasePalindrome("A man, a plan, a canal: Panama") && !isPhrasePalindrome("not a palindrome") && isPhrasePalindrome("..,"));
    mt19937 rng(7);
    for (int t = 0; t < 400; ++t) {
        string s(rng() % 9, 'a');
        for (char& c : s) c = 'a' + rng() % 2;
        assert(changesToPalindrome(s) == bruteChanges(s));       // two letters, so flipping a letter is the only change
        string p = appendToPalindrome(s);
        assert(isPalindrome(p) && p.substr(0, s.size()) == s);
        int shorter = 0;
        for (int add = 0; add < (int)(p.size() - s.size()); ++add)
            for (int bits = 0; bits < (1 << add); ++bits) {
                string q = s;
                for (int k = 0; k < add; ++k) q += 'a' + (bits >> k & 1);
                shorter += isPalindrome(q);
            }
        assert(shorter == 0);
    }
    cout << "\nchanges match a search over flips, and no shorter palindrome starts with s, on 400 random strings\n";
}
