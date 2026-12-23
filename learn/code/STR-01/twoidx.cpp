// STR-01.05: two indexes through a string.
#include <bits/stdc++.h>
using namespace std;

// [region reverse-words]
// Reverse each word of a sentence in place. One index marks the start of a word, the other scans to its end.
string reverseEachWord(string s) {
    size_t i = 0;
    while (i < s.size()) {
        if (s[i] == ' ') { ++i; continue; }
        size_t j = i;
        while (j < s.size() && s[j] != ' ') ++j;     // s[i..j) is one word
        reverse(s.begin() + i, s.begin() + j);
        i = j;
    }
    return s;
}
// [endregion]

// [region split-words]
// Split on spaces by hand: i finds the start of a word, j finds its end. Several spaces in a row are fine.
vector<string> splitWords(const string& s) {
    vector<string> words;
    size_t i = 0;
    while (i < s.size()) {
        while (i < s.size() && s[i] == ' ') ++i;
        size_t j = i;
        while (j < s.size() && s[j] != ' ') ++j;
        if (j > i) words.push_back(s.substr(i, j - i));
        i = j;
    }
    return words;
}
// [endregion]

// [region window-vowels]
// Longest substring with at most k vowels. The window s[left..right] grows on the right and shrinks on the left
// whenever it holds too many vowels. Both indexes only move forward, so the whole scan is linear.
int longestWithFewVowels(const string& s, int k) {
    auto isVowel = [](char c) { return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u'; };
    int best = 0, left = 0, vowels = 0;
    for (int right = 0; right < (int)s.size(); ++right) {
        vowels += isVowel(s[right]);
        while (vowels > k) vowels -= isVowel(s[left++]);   // shrink until the window is allowed again
        best = max(best, right - left + 1);
    }
    return best;
}
// [endregion]

static int bruteWindow(const string& s, int k) {
    int best = 0, n = s.size();
    for (int i = 0; i < n; ++i)
        for (int j = i; j < n; ++j) {
            int v = 0;
            for (int p = i; p <= j; ++p) v += strchr("aeiou", s[p]) != nullptr;
            if (v <= k) best = max(best, j - i + 1);
        }
    return best;
}

int main() {
    assert(reverseEachWord("the quick  fox") == "eht kciuq  xof" && reverseEachWord("") == "" && reverseEachWord("ab") == "ba");
    assert(splitWords("  a  bc d ") == vector<string>({"a", "bc", "d"}) && splitWords("   ").empty());
    string s = "education";
    cout << "string " << s << ", at most 2 vowels\n\n| right | window | vowels | best so far |\n|---:|---|---:|---:|\n";
    int best = 0, left = 0, vowels = 0;
    auto isVowel = [](char c) { return strchr("aeiou", c) != nullptr; };
    for (int right = 0; right < (int)s.size(); ++right) {
        vowels += isVowel(s[right]);
        while (vowels > 2) vowels -= isVowel(s[left++]);
        best = max(best, right - left + 1);
        cout << "| " << right << " | " << s.substr(left, right - left + 1) << " | " << vowels << " | " << best << " |\n";
    }
    cout << "\nlongest: " << best << "\n\n";
    assert(best == longestWithFewVowels(s, 2) && best == 5);
    assert(longestWithFewVowels("", 3) == 0 && longestWithFewVowels("aeiou", 0) == 0 && longestWithFewVowels("bcd", 0) == 3);

    mt19937 rng(23);
    for (int t = 0; t < 500; ++t) {
        string x(rng() % 14, 'a');
        for (char& c : x) c = "abcde"[rng() % 5];
        int k = rng() % 4;
        assert(longestWithFewVowels(x, k) == bruteWindow(x, k));
    }
    cout << "window scan agrees with checking every substring on 500 random strings\n\n";
    cout << "| n | every substring (about n^3/6 steps) | window scan (about 2n steps) |\n|---:|---:|---:|\n";
    for (long long n : {100, 1000, 100000}) cout << "| " << n << " | " << n * n * n / 6 << " | " << 2 * n << " |\n";
}
