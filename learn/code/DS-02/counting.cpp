// DS-02.02: counting with prefix sums. A prefix table of 0/1 marks counts anything that can be tested per element.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region prefix-count]
// mark[i] = 1 if a[i] has the property, else 0. C[i] = how many of the first i elements have it.
template <class Pred>
vector<int> prefixCount(const vector<int>& a, Pred has) {
    vector<int> C(a.size() + 1, 0);
    for (size_t i = 0; i < a.size(); ++i) C[i + 1] = C[i] + (has(a[i]) ? 1 : 0);
    return C;
}
int countIn(const vector<int>& C, int l, int r) { return C[r] - C[l]; }       // elements in [l, r) with the property
// [endregion]

// [region letter-table]
// One prefix row per letter: L[c][i] = occurrences of letter c among the first i characters.
struct LetterTable {
    vector<array<int, 26>> L;                       // L[i][c], stored with the position first for cache-friendly building
    explicit LetterTable(const string& s) : L(s.size() + 1) {
        L[0].fill(0);
        for (size_t i = 0; i < s.size(); ++i) {
            L[i + 1] = L[i];
            ++L[i + 1][s[i] - 'a'];
        }
    }
    int count(char c, int l, int r) const { return L[r][c - 'a'] - L[l][c - 'a']; }      // half-open [l, r)
};
// [endregion]

// [region constant-run]
// Is a[l..r) all equal? Count the places where neighbours differ; if none lies inside the range, it is a single run.
vector<int> prefixChanges(const vector<int>& a) {
    vector<int> D(a.size() + 1, 0);                 // D[i + 1] = number of positions j in 1..i with a[j] != a[j - 1]
    for (size_t i = 1; i < a.size(); ++i) D[i + 1] = D[i] + (a[i] != a[i - 1] ? 1 : 0);
    return D;
}
bool allEqual(const vector<int>& D, int l, int r) { return r - l <= 1 || D[r] - D[l + 1] == 0; }
// [endregion]

// [region balance-walk]
// A running balance is a prefix sum of the moves. Its lowest value and the first time it goes below zero come from one pass.
struct Walk { ll lowest; int firstBelow; int zeros; };
Walk walkBalance(const vector<ll>& moves) {
    Walk w{LLONG_MAX, -1, 0};
    ll balance = 0;
    for (int i = 0; i < (int)moves.size(); ++i) {
        balance += moves[i];
        w.lowest = min(w.lowest, balance);
        if (balance < 0 && w.firstBelow == -1) w.firstBelow = i + 1;
        if (balance == 0) ++w.zeros;
    }
    return w;
}
// [endregion]

// [region first-reach]
// For non-negative values the prefix sums never decrease, so the first position whose prefix reaches a target is a binary search.
int firstReach(const vector<ll>& P, ll target) {
    return int(lower_bound(P.begin(), P.end(), target) - P.begin());    // P.size() if never reached
}
// [endregion]

int main() {
    vector<int> a = {12, 7, 18, 5, 20, 3, 15, 8, 6, 14};
    auto isEven = [](int x) { return x % 2 == 0; };
    vector<int> C = prefixCount(a, isEven);
    cout << "| i | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 |\n|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|\n| a[i] |";
    for (int x : a) cout << " " << x << " |";
    cout << " – |\n| even? |";
    for (int x : a) cout << " " << (isEven(x) ? 1 : 0) << " |";
    cout << " – |\n| C[i] |";
    for (int c : C) cout << " " << c << " |";
    cout << "\n\n";
    assert(C.back() == 6 && countIn(C, 2, 7) == 2);            // 18 and 20 lie in positions 2 to 6
    for (int l = 0; l <= 10; ++l)
        for (int r = l; r <= 10; ++r) {
            int loop = 0;
            for (int i = l; i < r; ++i) loop += isEven(a[i]);
            assert(loop == countIn(C, l, r));
        }

    string s = "abracadabraabracadabra";
    LetterTable T(s);
    cout << "| letter | range | by loop | by table |\n|---|---|---:|---:|\n";
    for (auto [c, l, r] : vector<tuple<char, int, int>>{{'a', 0, 11}, {'b', 3, 22}, {'r', 5, 9}, {'z', 0, 22}, {'a', 10, 10}}) {
        int loop = 0;
        for (int i = l; i < r; ++i) loop += s[i] == c;
        assert(loop == T.count(c, l, r));
        cout << "| " << c << " | [" << l << ", " << r << ") | " << loop << " | " << T.L[r][c - 'a'] << " - " << T.L[l][c - 'a'] << " = " << T.count(c, l, r) << " |\n";
    }
    cout << "\n";

    vector<int> runs = {4, 4, 4, 7, 7, 1, 1, 1, 1, 9};
    vector<int> D = prefixChanges(runs);
    cout << "| range | all equal | check by loop |\n|---|:---:|:---:|\n";
    for (auto [l, r] : vector<pair<int, int>>{{0, 3}, {0, 4}, {3, 5}, {5, 9}, {5, 10}, {6, 7}}) {
        bool loop = true;
        for (int i = l + 1; i < r; ++i) loop &= runs[i] == runs[l];
        assert(loop == allEqual(D, l, r));
        cout << "| [" << l << ", " << r << ") | " << (allEqual(D, l, r) ? "yes" : "no") << " | " << (loop ? "yes" : "no") << " |\n";
    }
    cout << "\n";

    vector<ll> moves = {5, -3, -4, 2, -1, 6, -8, 2};
    Walk w = walkBalance(moves);
    cout << "| move | balance |\n|---:|---:|\n";
    ll bal = 0;
    for (ll m : moves) { bal += m; cout << "| " << m << " | " << bal << " |\n"; }
    cout << "\nLowest balance " << w.lowest << ", first below zero after move " << w.firstBelow << "; balance is exactly zero after " << w.zeros << " move(s).\n\n";
    assert(w.lowest == -3 && w.firstBelow == 3 && w.zeros == 1);
    Walk w2 = walkBalance({4, -4, 3, -3, 1, -1});
    assert(w2.firstBelow == -1 && w2.zeros == 3 && w2.lowest == 0);

    vector<ll> gains = {3, 0, 4, 1, 5, 9, 2, 6};
    vector<ll> P(gains.size() + 1, 0);
    for (size_t i = 0; i < gains.size(); ++i) P[i + 1] = P[i] + gains[i];
    cout << "| target | first number of days whose total reaches it |\n|---:|---:|\n";
    for (ll t : {0LL, 3LL, 8LL, 15LL, 30LL, 31LL, 100LL}) {
        int k = firstReach(P, t);
        cout << "| " << t << " | " << (k == (int)P.size() ? string("never") : to_string(k)) << " |\n";
        int slow = 0;
        while (slow < (int)P.size() && P[slow] < t) ++slow;
        assert(slow == k);
    }
    cout << "\n";

    // Random checks of the table against loops.
    mt19937 rng(8);
    for (int t = 0; t < 300; ++t) {
        int n = 1 + rng() % 30;
        string str;
        for (int i = 0; i < n; ++i) str += char('a' + rng() % 4);
        LetterTable LT(str);
        for (int q = 0; q < 30; ++q) {
            int l = rng() % (n + 1), r = l + rng() % (n - l + 1);
            char c = 'a' + rng() % 5;
            int loop = 0;
            for (int i = l; i < r; ++i) loop += str[i] == c;
            assert(loop == LT.count(c, l, r));
        }
    }
    cout << "The letter table matched a loop on 9000 random queries.\n";
}
