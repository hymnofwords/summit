// NT-01.01: parity arguments. A quantity that cannot change parity rules out whole families of answers.
#include <bits/stdc++.h>
using namespace std;

// [region parity-of]
// Parity is the remainder after dividing by 2. The test "!= 0" is right for negative numbers too,
// because -3 % 2 is -1 in C++, and -1 is not 0.
bool isOdd(long long x) { return x % 2 != 0; }
// [endregion]

// [region flip-states]
// n coins in a row, as bits of a mask. One move flips exactly two different coins.
// Returns every mask that can be reached from the start mask by repeating the move.
set<int> reachable(int n, int start) {
    set<int> seen = {start};
    queue<int> todo;
    todo.push(start);
    while (!todo.empty()) {
        int mask = todo.front();
        todo.pop();
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j < n; ++j) {
                int next = mask ^ (1 << i) ^ (1 << j);
                if (seen.insert(next).second) todo.push(next);
            }
    }
    return seen;
}
// [endregion]

// [region inversions]
// Number of pairs that stand in the wrong order. Quadratic, which is fine for a check on short lists.
int inversions(const vector<int>& a) {
    int count = 0;
    for (size_t i = 0; i < a.size(); ++i)
        for (size_t j = i + 1; j < a.size(); ++j) count += a[i] > a[j];
    return count;
}

// Sort by swapping neighbours and count the swaps used.
int bubbleSwaps(vector<int> a) {
    int swaps = 0;
    for (size_t pass = 0; pass < a.size(); ++pass)
        for (size_t i = 0; i + 1 < a.size(); ++i)
            if (a[i] > a[i + 1]) { swap(a[i], a[i + 1]); ++swaps; }
    return swaps;
}
// [endregion]

// [region knight-walk]
// Squares a knight can stand on after exactly k moves from (0, 0) on an n by n board.
set<pair<int, int>> knightAfter(int n, int k) {
    set<pair<int, int>> now = {{0, 0}};
    const int dr[8] = {1, 2, 2, 1, -1, -2, -2, -1}, dc[8] = {2, 1, -1, -2, -2, -1, 1, 2};
    for (int step = 0; step < k; ++step) {
        set<pair<int, int>> next;
        for (auto [r, c] : now)
            for (int d = 0; d < 8; ++d) {
                int nr = r + dr[d], nc = c + dc[d];
                if (0 <= nr && nr < n && 0 <= nc && nc < n) next.insert({nr, nc});
            }
        now = next;
    }
    return now;
}
// [endregion]

// [region handshake]
// Degrees of a graph given as a list of edges on vertices 0..n-1.
vector<int> degrees(int n, const vector<pair<int, int>>& edges) {
    vector<int> deg(n, 0);
    for (auto [u, v] : edges) { ++deg[u]; ++deg[v]; }
    return deg;
}
// [endregion]

int main() {
    assert(isOdd(7) && isOdd(-7) && !isOdd(0) && !isOdd(-4));
    assert((-7) % 2 == -1);                                   // so "x % 2 == 1" would miss -7

    // Rules for sums and products, checked over a range that includes negative numbers.
    for (int a = -20; a <= 20; ++a)
        for (int b = -20; b <= 20; ++b) {
            assert(isOdd(a + b) == (isOdd(a) != isOdd(b)));
            assert(isOdd(a * b) == (isOdd(a) && isOdd(b)));
        }
    cout << "parity rules for a + b and a * b hold for every pair in -20..20\n\n";

    cout << "Flip exactly two of n coins at a time, starting from all tails.\n\n";
    cout << "| coins | masks that can be reached | masks in total | heads counts seen |\n|---:|---:|---:|---|\n";
    for (int n = 2; n <= 8; ++n) {
        set<int> got = reachable(n, 0);
        set<int> heads;
        for (int m : got) heads.insert(__builtin_popcount(m));
        for (int m : got) assert(__builtin_popcount(m) % 2 == 0);          // the invariant
        for (int m = 0; m < (1 << n); ++m)                                  // and nothing else is out of reach
            assert((got.count(m) == 1) == (__builtin_popcount(m) % 2 == 0));
        string list;
        for (int h : heads) list += (list.empty() ? "" : ", ") + to_string(h);
        cout << "| " << n << " | " << got.size() << " | " << (1 << n) << " | " << list << " |\n";
    }
    cout << "\nThe reachable masks are exactly the ones with an even number of heads.\n\n";

    cout << "Sorting by swapping neighbours.\n\n| list | inversions | swaps used | same parity |\n|---|---:|---:|:---:|\n";
    for (vector<int> a : vector<vector<int>>{{2, 1, 3}, {3, 2, 1}, {2, 3, 1}, {4, 1, 3, 2}, {1, 2, 3, 4}}) {
        string s;
        for (int x : a) s += (s.empty() ? "" : " ") + to_string(x);
        int inv = inversions(a), sw = bubbleSwaps(a);
        assert(inv == sw);
        assert(inv % 2 == sw % 2);
        cout << "| " << s << " | " << inv << " | " << sw << " | yes |\n";
    }
    mt19937 rng(5);
    for (int t = 0; t < 400; ++t) {
        int n = 1 + rng() % 9;
        vector<int> a(n);
        iota(a.begin(), a.end(), 1);
        shuffle(a.begin(), a.end(), rng);
        assert(inversions(a) % 2 == bubbleSwaps(a) % 2);
        // a random swap of any two positions changes the parity of the inversion count
        int i = rng() % n, j = rng() % n;
        if (i != j) {
            vector<int> b = a;
            swap(b[i], b[j]);
            assert((inversions(a) + inversions(b)) % 2 == 1);
        }
    }
    cout << "\nOn 400 random lists, swapping any two entries flipped the parity of the inversion count.\n\n";

    cout << "A knight starts on (0, 0) of a 6 by 6 board. Colour of a square is (row + column) mod 2.\n\n";
    cout << "| moves | squares reachable | colour of every one of them |\n|---:|---:|:---:|\n";
    for (int k = 0; k <= 6; ++k) {
        auto got = knightAfter(6, k);
        for (auto [r, c] : got) assert((r + c) % 2 == k % 2);
        cout << "| " << k << " | " << got.size() << " | " << (k % 2 ? "odd" : "even") << " |\n";
    }
    cout << "\nAfter an odd number of moves the knight is on the other colour, so a round trip needs an even number of moves.\n\n";

    cout << "Handshakes: how many vertices have an odd degree?\n\n| vertices | edges | odd-degree vertices |\n|---:|---:|---:|\n";
    for (int t = 0; t < 400; ++t) {
        int n = 2 + rng() % 8;
        vector<pair<int, int>> edges;
        for (int u = 0; u < n; ++u)
            for (int v = u + 1; v < n; ++v)
                if (rng() % 3 == 0) edges.push_back({u, v});
        vector<int> deg = degrees(n, edges);
        int odd = 0, sum = 0;
        for (int d : deg) { odd += d % 2; sum += d; }
        assert(sum == 2 * (int)edges.size());
        assert(odd % 2 == 0);
        if (t < 5) cout << "| " << n << " | " << edges.size() << " | " << odd << " |\n";
    }
    cout << "\nThe count of odd-degree vertices was even on all 400 random graphs.\n";
}
