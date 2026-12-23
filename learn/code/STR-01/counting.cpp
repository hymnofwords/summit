// STR-01.01: counting letters with an array of 26.
#include <bits/stdc++.h>
using namespace std;

// [region count-letters]
// One cell for each lowercase letter. 'a' maps to index 0, 'b' to 1, ... 'z' to 25.
array<int, 26> countLetters(const string& s) {
    array<int, 26> count{};                          // all zeros
    for (char c : s)
        if ('a' <= c && c <= 'z') ++count[c - 'a'];  // ignore anything else
    return count;
}
// [endregion]

// [region most-common]
// The letter that occurs most often. When two letters tie, the alphabetically first one wins,
// because the scan goes from 'a' upwards and only a strictly larger count replaces the best.
pair<char, int> mostCommon(const string& s) {
    array<int, 26> count = countLetters(s);
    int best = 0;
    for (int i = 1; i < 26; ++i)
        if (count[i] > count[best]) best = i;
    return {char('a' + best), count[best]};
}
// [endregion]

// [region first-unique]
// Position of the first letter that occurs exactly once, or -1. Two passes: count, then look.
int firstUnique(const string& s) {
    array<int, 26> count = countLetters(s);
    for (int i = 0; i < (int)s.size(); ++i)
        if (count[s[i] - 'a'] == 1) return i;
    return -1;
}
// [endregion]

int main() {
    string text = "mississippi";
    array<int, 26> count = countLetters(text);
    cout << "text: " << text << "\n\n| letter | index | count |\n|:---:|---:|---:|\n";
    for (int i = 0; i < 26; ++i)
        if (count[i]) cout << "| " << char('a' + i) << " | " << i << " | " << count[i] << " |\n";
    auto [letter, times] = mostCommon(text);
    cout << "\nmost common: " << letter << " (" << times << " times)\n\n";
    assert(letter == 'i' && times == 4);            // i and s both occur 4 times; i comes first

    assert(mostCommon("zzaa") == make_pair('a', 2));
    assert(mostCommon("q") == make_pair('q', 1));
    assert(firstUnique("swiss") == 1 && firstUnique("aabb") == -1 && firstUnique("") == -1);
    assert(countLetters("Hi, you!")[('h' - 'a')] == 0);     // capital H is not counted

    mt19937 rng(9);
    for (int t = 0; t < 500; ++t) {
        string s(rng() % 12, 'a');
        for (char& c : s) c = 'a' + rng() % 4;
        map<char, int> reference;
        for (char c : s) ++reference[c];
        array<int, 26> got = countLetters(s);
        for (auto [c, k] : reference) assert(got[c - 'a'] == k);
        int total = accumulate(got.begin(), got.end(), 0);
        assert(total == (int)s.size());
    }
    cout << "counts agree with std::map on 500 random strings\n\n";

    cout << "| string | most common | first unique at |\n|---|---|---:|\n";
    for (string s : {"banana", "swiss", "aabb", "level"}) {
        auto [c, k] = mostCommon(s);
        cout << "| " << s << " | " << c << " x" << k << " | " << firstUnique(s) << " |\n";
    }
}
