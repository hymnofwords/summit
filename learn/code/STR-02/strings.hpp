#pragma once
#include <algorithm>
#include <array>
#include <string>
#include <vector>

// [region prefix]
// pi[i] = length of the longest proper border of s.substr(0, i + 1).
inline std::vector<int> prefix_function(const std::string& s) {
    std::vector<int> pi(s.size(), 0);
    for (int i = 1; i < static_cast<int>(s.size()); ++i) {
        int k = pi[i - 1];
        while (k > 0 && s[i] != s[k]) k = pi[k - 1];
        if (s[i] == s[k]) ++k;
        pi[i] = k;
    }
    return pi;
}
// [endregion]

// [region kmp]
// Start positions of every occurrence of p in t, overlaps included. p must not be empty.
inline std::vector<int> kmp_find(const std::string& t, const std::string& p) {
    std::vector<int> pi = prefix_function(p), found;
    const int m = static_cast<int>(p.size());
    int k = 0;                                   // characters of p matched so far
    for (int i = 0; i < static_cast<int>(t.size()); ++i) {
        while (k > 0 && t[i] != p[k]) k = pi[k - 1];
        if (t[i] == p[k]) ++k;
        if (k == m) {
            found.push_back(i - m + 1);
            k = pi[k - 1];                       // keep the overlap alive
        }
    }
    return found;
}
// [endregion]

// [region z]
// z[i] = length of the longest common prefix of s and s.substr(i). z[0] = size.
inline std::vector<int> z_function(const std::string& s) {
    const int n = static_cast<int>(s.size());
    std::vector<int> z(n, 0);
    if (n > 0) z[0] = n;
    for (int i = 1, l = 0, r = 0; i < n; ++i) {  // [l, r) is the furthest-reaching copy
        if (i < r) z[i] = std::min(r - i, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) ++z[i];
        if (i + z[i] > r) {
            l = i;
            r = i + z[i];
        }
    }
    return z;
}
// [endregion]

// [region periods]
// Every border length of s, longest first (s itself and the empty border left out).
inline std::vector<int> borders(const std::string& s) {
    std::vector<int> out;
    if (s.empty()) return out;
    std::vector<int> pi = prefix_function(s);
    for (int k = pi.back(); k > 0; k = pi[k - 1]) out.push_back(k);
    return out;
}

// Smallest p with s[i] == s[i + p] for every valid i. s must not be empty.
inline int smallest_period(const std::string& s) {
    return static_cast<int>(s.size()) - prefix_function(s).back();
}

// Length of the shortest block that, repeated a whole number of times, gives s.
inline int primitive_block(const std::string& s) {
    int n = static_cast<int>(s.size()), p = smallest_period(s);
    return n % p == 0 ? p : n;
}
// [endregion]

// [region automaton]
// go[k][c] = how much of p is matched after reading letter c with k already matched.
// p must be non-empty and use only 'a'..'z'.
inline std::vector<std::array<int, 26>> build_automaton(const std::string& p) {
    const int m = static_cast<int>(p.size());
    std::vector<int> pi = prefix_function(p);
    std::vector<std::array<int, 26>> go(m + 1);
    for (int k = 0; k <= m; ++k) {
        for (int c = 0; c < 26; ++c) {
            if (k < m && p[k] - 'a' == c) go[k][c] = k + 1;   // the next wanted letter
            else if (k == 0) go[k][c] = 0;                    // nothing to fall back on
            else go[k][c] = go[pi[k - 1]][c];                 // same as the shorter border
        }
    }
    return go;
}
// [endregion]
