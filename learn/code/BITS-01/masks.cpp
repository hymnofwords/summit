// BITS-01.07: a set of up to 32 (or 64) items stored in one integer.
#include <bits/stdc++.h>
using namespace std;
typedef unsigned int u32;

// [region set-operations]
// Items are numbered 0 .. n-1. Bit i of the mask is one when item i is in the set.
u32 fullSet(int n) { return n >= 32 ? ~0u : (1u << n) - 1; }       // the set of all n items
u32 add(u32 s, int i)       { return s | (1u << i); }
u32 removeItem(u32 s, int i){ return s & ~(1u << i); }
bool contains(u32 s, int i) { return (s >> i) & 1; }
u32 unite(u32 a, u32 b)     { return a | b; }
u32 common(u32 a, u32 b)    { return a & b; }
u32 without(u32 a, u32 b)   { return a & ~b; }                      // items of a that are not in b
u32 complement(u32 s, int n){ return fullSet(n) ^ s; }              // everything not in s
bool isSubset(u32 a, u32 b) { return (a & ~b) == 0; }               // every item of a is in b
int  size(u32 s)            { return __builtin_popcount(s); }
// [endregion]

// [region count-valid-lists]
// Guest lists with no pair of people who cannot sit together. conflict[i] is the set of people item i cannot be with.
// Walk over all 2^n masks; a mask is a valid list if no member's conflict set meets the mask.
long long countValidLists(int n, const vector<u32>& conflict) {
    long long valid = 0;
    for (u32 mask = 0; mask < (1u << n); ++mask) {
        bool ok = true;
        for (int i = 0; i < n && ok; ++i)
            if (contains(mask, i) && (conflict[i] & mask) != 0) ok = false;
        valid += ok;
    }
    return valid;
}
// [endregion]

// [region smallest-cover]
// People have skills (bit j = skill j). Smallest team that has every skill, and how many teams of that size exist.
// have[mask] is the union of the skills of the people in mask, built from the mask with its lowest person removed.
pair<int, long long> smallestCover(int n, int skills, const vector<u32>& skill) {
    vector<u32> have(1u << n, 0);
    int best = -1;
    long long ways = 0;
    for (u32 mask = 1; mask < (1u << n); ++mask) {
        int lowest = __builtin_ctz(mask);
        have[mask] = have[mask & (mask - 1)] | skill[lowest];       // mask & (mask - 1) is mask without its lowest item
        if (have[mask] == fullSet(skills)) {
            int sz = size(mask);
            if (best == -1 || sz < best) { best = sz; ways = 1; }
            else if (sz == best) ++ways;
        }
    }
    return {best, ways};
}
// [endregion]

static string items(u32 s, int n) {
    string out = "{";
    bool first = true;
    for (int i = 0; i < n; ++i)
        if (contains(s, i)) { out += (first ? "" : ", ") + to_string(i); first = false; }
    return out + "}";
}
static string bits(u32 x, int w) { string s; for (int i = w - 1; i >= 0; --i) s += ((x >> i) & 1) ? '1' : '0'; return s; }

int main() {
    u32 A = 0;
    for (int i : {0, 2, 3, 6}) A = add(A, i);
    u32 B = 0;
    for (int i : {2, 3, 4, 7}) B = add(B, i);
    cout << "Order forms with 8 dishes (numbered 0 to 7):\n\n| set | items | bits | number |\n|---|---|---|---:|\n";
    auto row = [&](const string& name, u32 s) { cout << "| " << name << " | " << items(s, 8) << " | " << bits(s, 8) << " | " << s << " |\n"; };
    row("A", A); row("B", B); row("A \\| B (union)", unite(A, B)); row("A & B (common)", common(A, B));
    row("A without B", without(A, B)); row("not A", complement(A, 8));
    cout << "\n";
    assert(A == 77 && B == 156 && unite(A, B) == 221 && common(A, B) == 12 && without(A, B) == 65 && complement(A, 8) == 178);
    assert(isSubset(common(A, B), A) && !isSubset(A, B) && size(A) == 4 && size(unite(A, B)) == 6);
    assert(removeItem(A, 6) == 13 && add(removeItem(A, 6), 6) == A && fullSet(32) == 0xFFFFFFFFu);

    int n = 5;
    vector<u32> conflict(n, 0);
    auto clash = [&](int a, int b) { conflict[a] = add(conflict[a], b); conflict[b] = add(conflict[b], a); };
    clash(0, 1); clash(1, 2); clash(3, 4);
    long long valid = countValidLists(n, conflict);
    cout << "Five guests; pairs 0-1, 1-2 and 3-4 cannot sit together. Valid guest lists (including the empty one): " << valid << " out of " << (1 << n) << ".\n\n";
    assert(valid == 15);

    // people 0..5, skills 0..4
    vector<u32> skill = {0b00011, 0b00110, 0b01100, 0b11000, 0b10001, 0b00100};
    cout << "| person | skills |\n|---:|---|\n";
    for (int i = 0; i < 6; ++i) cout << "| " << i << " | " << items(skill[i], 5) << " |\n";
    auto sc = smallestCover(6, 5, skill);
    cout << "\nSmallest team covering all 5 skills: " << sc.first << " people, in " << sc.second << " different ways.\n\n";
    {
        int bestSize = -1; long long ways = 0;
        for (u32 mask = 1; mask < 64; ++mask) {
            u32 have = 0;
            for (int i = 0; i < 6; ++i) if (contains(mask, i)) have |= skill[i];
            if (have == 31) { int sz = size(mask); if (bestSize == -1 || sz < bestSize) { bestSize = sz; ways = 1; } else if (sz == bestSize) ++ways; }
        }
        assert(sc.first == bestSize && sc.second == ways && sc.first == 3);
    }

    mt19937 rng(23);
    for (int t = 0; t < 2000; ++t) {
        int nn = 1 + rng() % 8;
        vector<u32> cf(nn, 0);
        for (int k = 0; k < 6; ++k) {
            int a = rng() % nn, b = rng() % nn;
            if (a != b) { cf[a] = add(cf[a], b); cf[b] = add(cf[b], a); }
        }
        long long slow = 0;
        for (u32 mask = 0; mask < (1u << nn); ++mask) {
            vector<int> in;
            for (int i = 0; i < nn; ++i) if (contains(mask, i)) in.push_back(i);
            bool ok = true;
            for (int a : in) for (int b : in) if (a != b && contains(cf[a], b)) ok = false;
            slow += ok;
        }
        assert(countValidLists(nn, cf) == slow);
        int k = 1 + rng() % 5;
        vector<u32> sk(nn);
        for (u32& s : sk) s = rng() & fullSet(k);
        auto got = smallestCover(nn, k, sk);
        int bs = -1; long long w = 0;
        for (u32 mask = 1; mask < (1u << nn); ++mask) {
            u32 have = 0;
            for (int i = 0; i < nn; ++i) if (contains(mask, i)) have |= sk[i];
            if (have == fullSet(k)) { int sz = __builtin_popcount(mask); if (bs == -1 || sz < bs) { bs = sz; w = 1; } else if (sz == bs) ++w; }
        }
        assert(got.first == bs && got.second == w);
        set<int> sa, sb;
        u32 ma = rng() & 0xFF, mb = rng() & 0xFF;
        for (int i = 0; i < 8; ++i) { if (contains(ma, i)) sa.insert(i); if (contains(mb, i)) sb.insert(i); }
        set<int> su, si, sd;
        set_union(sa.begin(), sa.end(), sb.begin(), sb.end(), inserter(su, su.begin()));
        set_intersection(sa.begin(), sa.end(), sb.begin(), sb.end(), inserter(si, si.begin()));
        set_difference(sa.begin(), sa.end(), sb.begin(), sb.end(), inserter(sd, sd.begin()));
        auto toMask = [](const set<int>& s) { u32 m = 0; for (int i : s) m = add(m, i); return m; };
        assert(unite(ma, mb) == toMask(su) && common(ma, mb) == toMask(si) && without(ma, mb) == toMask(sd));
        assert(isSubset(ma, mb) == includes(sb.begin(), sb.end(), sa.begin(), sa.end()));
    }
    cout << "Set operations, valid lists and the smallest cover matched std::set and plain loops on 2000 random cases.\n";
}
