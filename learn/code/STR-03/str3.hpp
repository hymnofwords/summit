#pragma once
#include <algorithm>
#include <array>
#include <cstdint>
#include <string>
#include <vector>

// [region trie]
// Words of lowercase letters. pass[v] = stored words going through node v, ends[v] = words ending there.
struct Trie {
    std::vector<std::array<int, 26>> go{1};   // node 0 is the root (the empty prefix); 0 also means "no child"
    std::vector<int> pass{0}, ends{0};

    void add(const std::string& w, int delta = 1) {   // delta = -1 removes a word that is stored
        int v = 0;
        pass[0] += delta;
        for (char ch : w) {
            int c = ch - 'a';
            if (go[v][c] == 0) {
                go[v][c] = static_cast<int>(go.size());   // write the number first: push_back may move the array
                go.push_back({});
                pass.push_back(0);
                ends.push_back(0);
            }
            v = go[v][c];
            pass[v] += delta;
        }
        ends[v] += delta;
    }
    int node(const std::string& w) const {   // node spelling w, or -1
        int v = 0;
        for (char ch : w) {
            v = go[v][ch - 'a'];
            if (v == 0) return -1;
        }
        return v;
    }
    bool contains(const std::string& w) const { int v = node(w); return v >= 0 && ends[v] > 0; }
    int count_prefix(const std::string& w) const { int v = node(w); return v < 0 ? 0 : pass[v]; }
};
// [endregion]

// [region splits]
// Ways to cut text into stored words, modulo 1e9+7. The words must be distinct and non-empty.
inline int count_splits(const Trie& t, const std::string& text) {
    const int MOD = 1000000007, n = static_cast<int>(text.size());
    std::vector<int> ways(n + 1, 0);
    ways[n] = 1;                                   // the empty rest: one way
    for (int i = n - 1; i >= 0; --i) {
        for (int v = 0, j = i; j < n; ++j) {       // walk the trie along the text from i
            v = t.go[v][text[j] - 'a'];
            if (v == 0) break;                     // no stored word starts like this
            if (t.ends[v] > 0) ways[i] = (ways[i] + ways[j + 1]) % MOD;
        }
    }
    return ways[0];
}
// [endregion]

// [region xortrie]
// A trie of 30-bit numbers, highest bit first. Values must lie in [0, 2^30).
struct XorTrie {
    static constexpr int BITS = 30;
    std::vector<std::array<int, 2>> go{1};
    std::vector<int> cnt{0};

    void add(int x, int delta = 1) {
        int v = 0;
        cnt[0] += delta;
        for (int b = BITS - 1; b >= 0; --b) {
            int c = x >> b & 1;
            if (go[v][c] == 0) {
                go[v][c] = static_cast<int>(go.size());
                go.push_back({});
                cnt.push_back(0);
            }
            v = go[v][c];
            cnt[v] += delta;
        }
    }
    bool alive(int v) const { return v != 0 && cnt[v] > 0; }

    int best(int x) const {   // largest x ^ y over stored y; the trie must hold at least one number
        int v = 0, result = 0;
        for (int b = BITS - 1; b >= 0; --b) {
            int want = (x >> b & 1) ^ 1;          // the opposite bit makes this bit of the answer 1
            if (alive(go[v][want])) {
                result |= 1 << b;
                v = go[v][want];
            } else {
                v = go[v][want ^ 1];
            }
        }
        return result;
    }
    int count_below(int x, int limit) const {   // how many stored y have (x ^ y) < limit, 0 <= limit < 2^30
        int v = 0, total = 0;
        for (int b = BITS - 1; b >= 0; --b) {
            int xb = x >> b & 1, lb = limit >> b & 1;
            if (lb == 1) {
                int smaller = go[v][xb];          // equal bit gives 0 here, below the limit's 1
                if (smaller != 0) total += cnt[smaller];
                v = go[v][xb ^ 1];
            } else {
                v = go[v][xb];                    // must give 0 to stay tied
            }
            if (v == 0) break;
        }
        return total;
    }
};
// [endregion]

// [region subxor]
// Largest XOR of a non-empty block of neighbours. a must be non-empty, values in [0, 2^30).
inline int max_block_xor(const std::vector<int>& a) {
    XorTrie t;
    t.add(0);                        // the empty prefix
    int prefix = 0, answer = 0;
    for (int x : a) {
        prefix ^= x;
        answer = std::max(answer, t.best(prefix));   // ask before adding: the block is non-empty
        t.add(prefix);
    }
    return answer;
}
// [endregion]

// [region manacher]
// p[i] = length of the longest palindrome of s centred at position i of "#s0#s1#...#".
// Centre i is a letter when i is odd and a gap when i is even. The result has size 2n+1.
inline std::vector<int> manacher(const std::string& s) {
    const int m = 2 * static_cast<int>(s.size()) + 1;
    std::string t(m, '#');
    for (std::size_t i = 0; i < s.size(); ++i) t[2 * i + 1] = s[i];
    std::vector<int> p(m, 0);
    for (int i = 0, l = 0, r = -1; i < m; ++i) {      // [l, r] reaches furthest right so far
        if (i <= r) p[i] = std::min(r - i, p[l + r - i]);
        while (i - p[i] - 1 >= 0 && i + p[i] + 1 < m && t[i - p[i] - 1] == t[i + p[i] + 1]) ++p[i];
        if (i + p[i] > r) {
            l = i - p[i];
            r = i + p[i];
        }
    }
    return p;
}
// Is s[l..r) (r not included) a palindrome? Needs 0 <= l <= r <= n.
inline bool is_palindrome(const std::vector<int>& p, int l, int r) { return p[l + r] >= r - l; }
// [endregion]

// [region modmul]
inline constexpr std::uint64_t MOD61 = (1ULL << 61) - 1;
inline std::uint64_t add61(std::uint64_t a, std::uint64_t b) { a += b; return a >= MOD61 ? a - MOD61 : a; }
inline std::uint64_t mul61(std::uint64_t a, std::uint64_t b) {
    unsigned __int128 z = static_cast<unsigned __int128>(a) * b;
    std::uint64_t r = static_cast<std::uint64_t>(z & MOD61) + static_cast<std::uint64_t>(z >> 61);
    return r >= MOD61 ? r - MOD61 : r;
}
// [endregion]

// [region palhash]
// Palindrome tests on a fixed string: one prefix hash of s and one of s reversed.
struct PalHash {
    int n;
    std::vector<std::uint64_t> fwd, bwd, pw;
    PalHash(const std::string& s, std::uint64_t base)
        : n(static_cast<int>(s.size())), fwd(n + 1, 0), bwd(n + 1, 0), pw(n + 1, 1) {
        for (int i = 0; i < n; ++i) {
            pw[i + 1] = mul61(pw[i], base);
            fwd[i + 1] = add61(mul61(fwd[i], base), static_cast<unsigned char>(s[i]));
            bwd[i + 1] = add61(mul61(bwd[i], base), static_cast<unsigned char>(s[n - 1 - i]));
        }
    }
    static std::uint64_t cut(const std::vector<std::uint64_t>& h, const std::vector<std::uint64_t>& pw, int l, int len) {
        return add61(h[l + len], MOD61 - mul61(h[l], pw[len]));
    }
    std::uint64_t forward(int l, int len) const { return cut(fwd, pw, l, len); }          // s[l], s[l+1], ...
    std::uint64_t backward(int r, int len) const { return cut(bwd, pw, n - r, len); }     // s[r-1], s[r-2], ...
    bool is_palindrome(int l, int r) const { return forward(l, r - l) == backward(r, r - l); }
};
// [endregion]

// [region editable]
// Palindrome tests while single letters change. Two Fenwick trees hold s[i]*B^i and s[i]*B^(n-1-i).
struct EditablePal {
    int n;
    std::string s;
    std::vector<std::uint64_t> pw, f, g;
    EditablePal(const std::string& text, std::uint64_t base)
        : n(static_cast<int>(text.size())), s(text), pw(2 * n + 1, 1), f(n + 1, 0), g(n + 1, 0) {
        for (int i = 1; i <= 2 * n; ++i) pw[i] = mul61(pw[i - 1], base);
        for (int i = 0; i < n; ++i) put(i, static_cast<unsigned char>(s[i]));
    }
    void put(int i, std::uint64_t diff) {          // add diff to the letter value at i
        std::uint64_t a = mul61(diff, pw[i]), b = mul61(diff, pw[n - 1 - i]);
        for (int k = i + 1; k <= n; k += k & -k) {
            f[k] = add61(f[k], a);
            g[k] = add61(g[k], b);
        }
    }
    void set(int i, char ch) {
        put(i, add61(static_cast<unsigned char>(ch), MOD61 - static_cast<unsigned char>(s[i])));
        s[i] = ch;
    }
    static std::uint64_t sum(const std::vector<std::uint64_t>& t, int k) {   // first k letters
        std::uint64_t total = 0;
        for (; k > 0; k -= k & -k) total = add61(total, t[k]);
        return total;
    }
    bool is_palindrome(int l, int r) const {       // s[l..r)
        std::uint64_t F = add61(sum(f, r), MOD61 - sum(f, l));
        std::uint64_t G = add61(sum(g, r), MOD61 - sum(g, l));
        return mul61(G, pw[l + r]) == mul61(F, pw[n]);   // equal when G = F * B^(n-l-r)
    }
};
// [endregion]

// [region automaton]
// go[k][c] = letters of p matched after reading c with k already matched. p: non-empty, 'a'..'z'.
inline std::vector<std::array<int, 26>> build_automaton(const std::string& p) {
    const int m = static_cast<int>(p.size());
    std::vector<std::array<int, 26>> go(m + 1);
    for (int c = 0; c < 26; ++c) go[0][c] = (p[0] - 'a' == c);
    for (int k = 1, back = 0; k <= m; ++k) {          // back = longest border of p[0..k)
        go[k] = go[back];
        if (k < m) {
            go[k][p[k] - 'a'] = k + 1;
            back = go[back][p[k] - 'a'];
        }
    }
    return go;
}
// [endregion]

// [region block]
// What a piece of text does to the automaton, for every possible starting state.
struct Block {
    std::vector<int> to;             // to[q]   = state after reading the piece from state q
    std::vector<long long> hits;     // hits[q] = occurrences that end inside the piece, starting from q
};
inline Block one_letter(const std::vector<std::array<int, 26>>& go, char ch) {
    const int m = static_cast<int>(go.size()) - 1;
    Block b{std::vector<int>(m + 1), std::vector<long long>(m + 1)};
    for (int q = 0; q <= m; ++q) {
        b.to[q] = go[q][ch - 'a'];
        b.hits[q] = (b.to[q] == m);
    }
    return b;
}
// The piece "a then b". With mod > 0 the counts are kept modulo mod.
inline Block join(const Block& a, const Block& b, long long mod = 0) {
    Block c{std::vector<int>(a.to.size()), std::vector<long long>(a.to.size())};
    for (std::size_t q = 0; q < a.to.size(); ++q) {
        int middle = a.to[q];                        // the state handed from a to b
        c.to[q] = b.to[middle];
        c.hits[q] = a.hits[q] + b.hits[middle];
        if (mod > 0) c.hits[q] %= mod;
    }
    return c;
}
// [endregion]

// [region rotation]
// Smallest start index of the lexicographically smallest rotation of s. s must be non-empty.
inline int min_rotation(const std::string& s) {
    const int n = static_cast<int>(s.size());
    int i = 0, j = 1, k = 0;                 // two candidate starts and their agreed length
    while (i < n && j < n && k < n) {
        char a = s[(i + k) % n], b = s[(j + k) % n];
        if (a == b) {
            ++k;
            continue;
        }
        if (a > b) i += k + 1;               // every start i..i+k loses
        else j += k + 1;                     // every start j..j+k loses
        if (i == j) ++j;
        k = 0;
    }
    return std::min(i, j);
}
inline std::string canonical(const std::string& s) {
    int at = min_rotation(s);
    return s.substr(at) + s.substr(0, at);
}
// [endregion]
