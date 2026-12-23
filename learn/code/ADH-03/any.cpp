// ADH-03.01: when any valid answer is accepted, build one and check it.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region distinct-summands]
// Write S as a sum of k different positive whole numbers, in increasing order. Empty result = impossible.
// Take 1, 2, ..., k-1 and let the last number soak up everything that is left.
vector<ll> distinctSummands(ll S, int k) {
    ll smallest = (ll)k * (k + 1) / 2;               // the least possible total is 1 + 2 + ... + k
    if (S < smallest) return {};
    vector<ll> out;
    for (int i = 1; i < k; ++i) out.push_back(i);
    out.push_back(S - (ll)(k - 1) * k / 2);          // always at least k, so it is different from the others
    return out;
}
// [endregion]

// [region no-palindrome-string]
// A string of length n over the first k letters in which no two equal letters are next to each other
// and no letter equals the one two places before it (so it has no palindrome of length 2 or 3).
// Repeating "abc" does it as soon as three letters are allowed.
string noPalindrome(int n, int k) {
    if (k >= 3) {
        string s;
        for (int i = 0; i < n; ++i) s += (char)('a' + i % 3);
        return s;
    }
    if (n == 1) return "a";
    if (k == 2 && n == 2) return "ab";
    return "";                                       // k = 1 with n >= 2, or k = 2 with n >= 3
}
// [endregion]

// [region checkers]
// A checker only asks "is this a valid answer?", whoever produced it.
bool validSummands(const vector<ll>& a, ll S, int k) {
    if ((int)a.size() != k) return false;
    ll sum = 0;
    for (int i = 0; i < k; ++i) {
        if (a[i] < 1) return false;
        if (i > 0 && a[i] <= a[i - 1]) return false;   // increasing means all different
        sum += a[i];
    }
    return sum == S;
}
bool validString(const string& s, int n, int k) {
    if ((int)s.size() != n) return false;
    for (int i = 0; i < n; ++i) {
        if (s[i] < 'a' || s[i] >= 'a' + k) return false;
        if (i >= 1 && s[i] == s[i - 1]) return false;
        if (i >= 2 && s[i] == s[i - 2]) return false;
    }
    return true;
}
// [endregion]

// [region exists-by-brute]
// Does any valid answer exist? Try everything (small inputs only). Used to test the "impossible" claims.
bool summandsExist(ll S, int k, ll lowest = 1) {
    if (k == 0) return S == 0;
    for (ll v = lowest; v <= S; ++v)
        if (summandsExist(S - v, k - 1, v + 1)) return true;
    return false;
}
bool stringExists(string& s, int n, int k) {
    if ((int)s.size() == n) return true;
    for (int c = 0; c < k; ++c) {
        s.push_back('a' + c);
        bool ok = validString(s, (int)s.size(), k) && stringExists(s, n, k);
        s.pop_back();
        if (ok) return true;
    }
    return false;
}
// [endregion]

int main() {
    cout << "Four different positive numbers with sum S (k = 4, the least possible sum is 10):\n\n| S | answer | valid |\n|---:|---|:-:|\n";
    for (ll S : {9LL, 10LL, 11LL, 14LL, 20LL}) {
        auto a = distinctSummands(S, 4);
        string text;
        for (ll v : a) text += to_string(v) + " ";
        cout << "| " << S << " | " << (a.empty() ? string("impossible") : text) << " | " << (a.empty() ? "-" : validSummands(a, S, 4) ? "yes" : "NO") << " |\n";
        assert(a.empty() == (S < 10) && (a.empty() || validSummands(a, S, 4)));
    }
    cout << "\nStrings with no palindrome of length 2 or 3:\n\n| n | k = 2 | k = 3 |\n|---:|---|---|\n";
    for (int n = 1; n <= 5; ++n) {
        string a = noPalindrome(n, 2), b = noPalindrome(n, 3);
        cout << "| " << n << " | " << (a.empty() ? "impossible" : a) << " | " << b << " |\n";
        assert(validString(b, n, 3) && (a.empty() || validString(a, n, 2)));
    }
    cout << "\nA checker catches a wrong answer: \"abca\" is " << (validString("abca", 4, 3) ? "valid" : "invalid") << ", \"abab\" is " << (validString("abab", 4, 3) ? "valid" : "invalid") << ".\n\n";
    assert(validString("abca", 4, 3) && !validString("abab", 4, 3) && !validString("abb", 3, 3) && !validString("abd", 3, 3));
    assert(!validSummands({1, 2, 2}, 5, 3) && !validSummands({3, 2}, 5, 2) && validSummands({2, 3}, 5, 2));

    int checked = 0;
    for (ll S = 1; S <= 40; ++S)
        for (int k = 1; k <= 8; ++k) {
            auto a = distinctSummands(S, k);
            bool built = !a.empty();
            assert(built == summandsExist(S, k));        // we fail only when no answer exists
            if (built) assert(validSummands(a, S, k));   // and what we build is always valid
            ++checked;
        }
    for (int n = 1; n <= 9; ++n)
        for (int k = 1; k <= 4; ++k) {
            string s = noPalindrome(n, k), start;
            bool built = !s.empty();
            assert(built == stringExists(start, n, k));
            if (built) assert(validString(s, n, k));
            ++checked;
        }
    cout << "The two builders agreed with exhaustive search on " << checked << " small inputs: they succeed exactly when an answer exists, and every answer passes the checker.\n";
}
