// DS-01.01: frequency arrays. One counter per possible value.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region count-values]
// cnt[v] = how many times the value v appears. Values must lie in 0..maxValue.
vector<int> countValues(const vector<int>& a, int maxValue) {
    vector<int> cnt(maxValue + 1, 0);
    for (int x : a) ++cnt[x];
    return cnt;
}
// [endregion]

// [region mode-and-mex]
// The most common value (the smallest one if several tie) and the smallest value from 0 up that never appears.
struct Summary { int mode, modeCount, mex, appearOnce; };
Summary summarise(const vector<int>& cnt) {
    Summary s{0, 0, -1, 0};
    for (int v = 0; v < (int)cnt.size(); ++v) {
        if (cnt[v] > s.modeCount) { s.modeCount = cnt[v]; s.mode = v; }   // strict ">" keeps the smallest on a tie
        if (cnt[v] == 0 && s.mex == -1) s.mex = v;
        if (cnt[v] == 1) ++s.appearOnce;
    }
    if (s.mex == -1) s.mex = (int)cnt.size();                              // every value 0..max appeared
    return s;
}
// [endregion]

// [region letter-tiles]
// Can the word be spelled with the tiles? Compare two frequency arrays of 26 letters.
bool canSpell(const string& word, const string& tiles) {
    int have[26] = {}, need[26] = {};
    for (char c : tiles) ++have[c - 'a'];
    for (char c : word) ++need[c - 'a'];
    for (int i = 0; i < 26; ++i)
        if (need[i] > have[i]) return false;
    return true;
}
bool sameLetters(const string& x, const string& y) {
    int diff[26] = {};
    for (char c : x) ++diff[c - 'a'];
    for (char c : y) --diff[c - 'a'];
    for (int i = 0; i < 26; ++i)
        if (diff[i] != 0) return false;
    return true;
}
// [endregion]

// [region shifted-values]
// Values may be negative or start far from 0: subtract the smallest possible value so the index starts at 0.
vector<int> countShifted(const vector<int>& a, int lowest, int highest) {
    vector<int> cnt(highest - lowest + 1, 0);
    for (int x : a) ++cnt[x - lowest];            // the count of the value v is cnt[v - lowest]
    return cnt;
}
// [endregion]

// [region frequency-of-frequencies]
// How many values appear exactly k times, and how many elements are at most x.
vector<int> countOfCounts(const vector<int>& cnt, int maxN) {
    vector<int> byCount(maxN + 1, 0);
    for (int c : cnt) ++byCount[c];               // byCount[0] counts the absent values
    return byCount;
}
vector<ll> atMost(const vector<int>& cnt) {
    vector<ll> p(cnt.size() + 1, 0);              // p[x + 1] = number of elements with value <= x
    for (size_t v = 0; v < cnt.size(); ++v) p[v + 1] = p[v] + cnt[v];
    return p;
}
// [endregion]

// [region reset-touched]
// Many test cases share one big array: undo only what you touched, not the whole array.
struct Counter {
    vector<int> cnt;
    vector<int> touched;
    explicit Counter(int maxValue) : cnt(maxValue + 1, 0) {}
    void add(int v) { if (cnt[v]++ == 0) touched.push_back(v); }
    void reset() { for (int v : touched) cnt[v] = 0; touched.clear(); }
};
// [endregion]

int main() {
    vector<int> marks = {3, 7, 3, 0, 7, 3, 1, 5, 7, 2};
    vector<int> cnt = countValues(marks, 9);
    cout << "| value | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 |\n|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|\n| count |";
    for (int c : cnt) cout << " " << c << " |";
    cout << "\n\n";
    int total = 0;
    for (int c : cnt) total += c;
    assert(total == (int)marks.size());
    Summary s = summarise(cnt);
    cout << "Mode " << s.mode << " appears " << s.modeCount << " times; the smallest absent value is " << s.mex << "; " << s.appearOnce << " values appear exactly once.\n\n";
    assert(s.mode == 3 && s.modeCount == 3 && s.mex == 4 && s.appearOnce == 4);   // 3 and 7 both appear 3 times: the smaller wins
    vector<int> cnt2 = countValues({0, 1, 2, 3}, 3);
    assert(summarise(cnt2).mex == 4);
    assert(summarise(countValues({5, 5}, 5)).mex == 0);

    // A random check against sorting.
    mt19937 rng(12);
    for (int t = 0; t < 500; ++t) {
        int n = 1 + rng() % 30, m = rng() % 12;
        vector<int> a(n);
        for (int& x : a) x = rng() % (m + 1);
        Summary q = summarise(countValues(a, m));
        vector<int> b = a;
        sort(b.begin(), b.end());
        int bestCount = 0, bestValue = 0;
        for (size_t i = 0; i < b.size();) {
            size_t j = i;
            while (j < b.size() && b[j] == b[i]) ++j;
            if ((int)(j - i) > bestCount) { bestCount = j - i; bestValue = b[i]; }
            i = j;
        }
        assert(q.mode == bestValue && q.modeCount == bestCount);
        int mex = 0;
        while (binary_search(b.begin(), b.end(), mex)) ++mex;
        assert(q.mex == mex);
    }

    cout << "| word | tiles | can spell | same letters |\n|---|---|---|---|\n";
    for (auto [w, t] : vector<pair<string, string>>{{"cab", "abcc"}, {"book", "bokab"}, {"stone", "notes"}, {"stone", "tones"}, {"aab", "ab"}}) {
        cout << "| " << w << " | " << t << " | " << (canSpell(w, t) ? "yes" : "no") << " | " << (sameLetters(w, t) ? "yes" : "no") << " |\n";
    }
    assert(canSpell("cab", "abcc") && !canSpell("book", "bokab") && canSpell("stone", "notes") && !canSpell("aab", "ab"));
    assert(sameLetters("stone", "notes") && !sameLetters("aab", "abb"));
    cout << "\n";

    vector<int> temps = {-3, 0, -3, 2, -1, 0, -3, 4};
    vector<int> shifted = countShifted(temps, -5, 5);
    cout << "| temperature | -5 | -4 | -3 | -2 | -1 | 0 | 1 | 2 | 3 | 4 | 5 |\n|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|\n| count |";
    for (int c : shifted) cout << " " << c << " |";
    cout << "\n\n";
    assert(shifted[-3 + 5] == 3 && shifted[0 + 5] == 2 && shifted[4 + 5] == 1);

    vector<int> byCount = countOfCounts(cnt, (int)marks.size());
    cout << "| appears exactly k times | number of values |\n|---:|---:|\n";
    for (int k = 0; k <= 3; ++k) cout << "| " << k << " | " << byCount[k] << " |\n";
    assert(byCount[0] == 4 && byCount[1] == 4 && byCount[2] == 0 && byCount[3] == 2);   // values 4, 6, 8, 9 are absent
    vector<ll> p = atMost(cnt);
    cout << "\n| x | elements with value at most x |\n|---:|---:|\n";
    for (int x : {0, 2, 3, 5, 9}) cout << "| " << x << " | " << p[x + 1] << " |\n";
    assert(p[3 + 1] == 6 && p[9 + 1] == 10);
    cout << "\n";

    Counter c(1000000);
    long long steps = 0;
    for (int test = 0; test < 1000; ++test) {
        for (int i = 0; i < 20; ++i) c.add((test * 37 + i * 11) % 1000000);
        steps += c.touched.size();
        c.reset();
    }
    for (int v : c.cnt) assert(v == 0);
    cout << "1000 test cases of 20 values on an array of 1000001 counters: undoing only the touched entries took " << steps
         << " steps; clearing the whole array each time would have taken " << 1000LL * 1000001 << ".\n";
}
