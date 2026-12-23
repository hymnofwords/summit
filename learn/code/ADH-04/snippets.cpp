// Snippets for ADH-04. Each region is shown in an article section; main checks every one on small inputs.
#include <bits/stdc++.h>
using namespace std;

// [region lower-others]
// "Add 1 to every number except one" changes the gaps between numbers exactly as "take 1 from that one number" would.
// So the job is to bring every number down to the smallest one, one unit at a time.
long long fewestRaises(const vector<long long>& a) {
    long long smallest = *min_element(a.begin(), a.end());
    long long total = 0;
    for (long long x : a) total += x - smallest;
    return total;
}
// [endregion]

// [region king-blocks]
// Cut the board into 2 x 2 blocks (a short block at an edge still counts). A block holds at most one king,
// and one king per block fits: use the top-left square of every block.
long long mostKings(long long rows, long long cols) {
    return ((rows + 1) / 2) * ((cols + 1) / 2);
}
// [endregion]

// [region lamp-parity]
// Every move toggles two neighbours, so the number of lit lamps changes by -2, 0 or +2: its parity never changes.
// All dark means zero lit, which is even. With two or more lamps an even count can always be cleared.
bool canSwitchOff(const string& lamps) {
    int lit = (int)count(lamps.begin(), lamps.end(), '1');
    if (lamps.size() == 1) return lit == 0;
    return lit % 2 == 0;
}
// [endregion]

// [region swap-parity]
// One neighbour swap fixes or creates exactly one out-of-order pair, so the parity of the pair count flips every move.
// Exactly k moves are possible when k is at least the pair count, has the same parity, and a spare pair of moves
// can be wasted (swap two neighbours and swap them back) whenever there are two or more numbers.
bool sortableInExactly(const vector<int>& p, long long k) {
    long long pairs = 0;
    for (size_t i = 0; i < p.size(); ++i)
        for (size_t j = i + 1; j < p.size(); ++j) pairs += p[i] > p[j];
    if (k < pairs || (k - pairs) % 2 != 0) return false;
    return k == pairs || p.size() >= 2;
}
// [endregion]

// [region small-table]
// The cheap way to see a pattern: compute the answer for tiny inputs by the plain definition and look at the table.
int quotientsByDefinition(int n) {
    set<int> seen;
    for (int k = 1; k <= n; ++k) seen.insert(n / k);
    return (int)seen.size();
}
// [endregion]

// [region distinct-quotients]
// The table says 2s or 2s - 1 where s is the integer square root. The formula, with the square root repaired against rounding.
long long distinctQuotients(long long n) {
    long long s = (long long)sqrtl((long double)n);
    while (s * s > n) --s;
    while ((s + 1) * (s + 1) <= n) ++s;
    return n >= s * (s + 1) ? 2 * s : 2 * s - 1;
}
// [endregion]

// [region doors-by-hand]
// Plain simulation, good for n up to a few thousand: pass p flips every p-th door.
int openDoorsBySimulation(int n) {
    vector<int> open(n + 1, 0);
    for (int pass = 1; pass <= n; ++pass)
        for (int d = pass; d <= n; d += pass) open[d] ^= 1;
    return (int)count(open.begin(), open.end(), 1);
}
// [endregion]

// [region open-doors]
// A door is flipped once per divisor, and divisors pair up (a, d / a); only a square has a partner that is itself.
// So exactly the squares stay open, and the number of squares up to n is the integer square root.
long long openDoors(long long n) {
    long long s = (long long)sqrtl((long double)n);
    while (s * s > n) --s;
    while ((s + 1) * (s + 1) <= n) ++s;
    return s;
}
// [endregion]

// [region smallest-derangement]
// Swap neighbours in pairs (2 1 4 3 ...); if three numbers are left at the end, rotate them (i+1 i+2 i).
vector<int> smallestDerangement(int n) {
    if (n == 1) return {};
    vector<int> p;
    int i = 1;
    while (n - i + 1 >= 4 || n - i + 1 == 2) { p.push_back(i + 1); p.push_back(i); i += 2; }
    if (i <= n) { p.push_back(i + 1); p.push_back(i + 2); p.push_back(i); }
    return p;
}
// [endregion]

// [region separated-ones]
// k ones need k - 1 zeros between them. To be small the string wants zeros first, so squeeze the ones to the right.
string smallestSeparated(int n, int k) {
    if (k == 0) return string(n, '0');
    if (2 * k - 1 > n) return "-1";
    string s(n - (2 * k - 1), '0');
    for (int i = 0; i < k - 1; ++i) s += "10";
    s += '1';
    return s;
}
// [endregion]

// [region swap-pairs]
// Lower bound: a neighbour swap removes at most one "1 somewhere before a 0" pair. Count those pairs.
long long fewestSwaps(const string& s) {
    long long ones = 0, pairs = 0;
    for (char c : s) {
        if (c == '1') ++ones;
        else pairs += ones;
    }
    return pairs;
}
// [endregion]

// [region sort-by-swaps]
// Matching construction: while a "10" stands next to each other, swap it. Every swap removes exactly one pair.
long long sortByAdjacentSwaps(string s) {
    long long moves = 0;
    bool changed = true;
    while (changed) {
        changed = false;
        for (size_t i = 0; i + 1 < s.size(); ++i)
            if (s[i] == '1' && s[i + 1] == '0') { swap(s[i], s[i + 1]); ++moves; changed = true; }
    }
    return moves;
}
// [endregion]

// [region smallest-ring]
// Climb through the even numbers, then come back down through the odd ones: every step is 1 or 2.
vector<int> smallestRing(int n) {
    vector<int> ring = {1};
    for (int v = 2; v <= n; v += 2) ring.push_back(v);
    for (int v = (n % 2 == 1 ? n : n - 1); v >= 3; v -= 2) ring.push_back(v);
    return ring;
}
// [endregion]

int main() {
    assert(fewestRaises({4, 7, 5}) == 4 && fewestRaises({3, 3}) == 0 && fewestRaises({9}) == 0);
    assert(mostKings(1, 1) == 1 && mostKings(2, 2) == 1 && mostKings(3, 5) == 6 && mostKings(4, 4) == 4 && mostKings(1000000000, 1000000000) == 250000000000000000LL);
    assert(canSwitchOff("11011") && canSwitchOff("10100") && !canSwitchOff("111") && !canSwitchOff("1") && canSwitchOff("0") && canSwitchOff("11"));
    assert(sortableInExactly({3, 1, 2}, 2) && sortableInExactly({3, 1, 2}, 4) && !sortableInExactly({3, 1, 2}, 3) && !sortableInExactly({3, 1, 2}, 0));
    assert(sortableInExactly({1}, 0) && !sortableInExactly({1}, 2) && sortableInExactly({1, 2}, 2));
    for (int n = 1; n <= 300; ++n) assert(quotientsByDefinition(n) == distinctQuotients(n));
    for (int n = 1; n <= 400; ++n) assert(openDoorsBySimulation(n) == openDoors(n));
    assert(smallestDerangement(1).empty());
    assert((smallestDerangement(2) == vector<int>{2, 1}) && (smallestDerangement(3) == vector<int>{2, 3, 1}));
    assert((smallestDerangement(5) == vector<int>{2, 1, 4, 5, 3}) && (smallestDerangement(6) == vector<int>{2, 1, 4, 3, 6, 5}));
    assert(smallestSeparated(5, 2) == "00101" && smallestSeparated(3, 3) == "-1" && smallestSeparated(4, 0) == "0000" && smallestSeparated(7, 4) == "1010101");
    assert(fewestSwaps("11010") == 5 && sortByAdjacentSwaps("11010") == 5 && fewestSwaps("0011") == 0 && fewestSwaps("1100") == 4);
    assert((smallestRing(7) == vector<int>{1, 2, 4, 6, 7, 5, 3}) && (smallestRing(4) == vector<int>{1, 2, 4, 3}) && smallestRing(1) == vector<int>{1});
    puts("snippets ok");
}
