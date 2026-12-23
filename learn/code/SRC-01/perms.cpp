// SRC-01.05: every order of n things, by recursion and by next_permutation.
#include <bits/stdc++.h>
using namespace std;

// [region perms-recursive]
// Build the order one place at a time. `used[i]` says whether item i is already placed.
void searchOrders(int n, vector<int>& order, vector<bool>& used, vector<vector<int>>& out) {
    if ((int)order.size() == n) {
        out.push_back(order);
        return;
    }
    for (int i = 0; i < n; ++i) {
        if (used[i]) continue;
        used[i] = true;
        order.push_back(i);
        searchOrders(n, order, used, out);
        order.pop_back();                           // undo both changes
        used[i] = false;
    }
}
// [endregion]

// [region perms-next]
// Start from the sorted order and step to the next one until there is none.
vector<vector<int>> ordersByNext(vector<int> items) {
    sort(items.begin(), items.end());               // next_permutation must start from the smallest order
    vector<vector<int>> out;
    do out.push_back(items);
    while (next_permutation(items.begin(), items.end()));
    return out;
}
// [endregion]

// [region tour]
// Shortest round trip that starts at city 0, visits every other city once and comes back.
long long shortestTour(const vector<vector<int>>& d) {
    int n = d.size();
    vector<int> order(n - 1);
    iota(order.begin(), order.end(), 1);            // the cities 1 .. n-1 in some order
    long long best = LLONG_MAX;
    do {
        long long length = d[0][order[0]];
        for (int i = 0; i + 1 < n - 1; ++i) length += d[order[i]][order[i + 1]];
        length += d[order[n - 2]][0];
        best = min(best, length);
    } while (next_permutation(order.begin(), order.end()));
    return best;
}
// [endregion]

static string show(const vector<int>& s) {
    string r;
    for (size_t i = 0; i < s.size(); ++i) r += (i ? " " : "") + to_string(s[i]);
    return r;
}

// [region seatings]
// Seat n people in a row so that no two people who dislike each other sit next to each other.
// Version 1: generate every order, then test it.
long long seatingsByTest(int n, const vector<vector<bool>>& dislike) {
    vector<int> order(n);
    iota(order.begin(), order.end(), 0);
    long long good = 0;
    do {
        bool ok = true;
        for (int i = 0; i + 1 < n; ++i)
            if (dislike[order[i]][order[i + 1]]) ok = false;
        good += ok;
    } while (next_permutation(order.begin(), order.end()));
    return good;
}

// Version 2: build the row left to right and refuse a neighbour who is disliked. `calls` counts the nodes visited.
void seat(int n, const vector<vector<bool>>& dislike, vector<int>& row, vector<bool>& used, long long& good, long long& calls) {
    ++calls;
    if ((int)row.size() == n) { ++good; return; }
    for (int p = 0; p < n; ++p) {
        if (used[p]) continue;
        if (!row.empty() && dislike[row.back()][p]) continue;     // prune: this neighbour is not allowed
        used[p] = true;
        row.push_back(p);
        seat(n, dislike, row, used, good, calls);
        row.pop_back();
        used[p] = false;
    }
}
// [endregion]

int main() {
    int n = 3;
    vector<vector<int>> rec;
    vector<int> order;
    vector<bool> used(n, false);
    searchOrders(n, order, used, rec);
    auto nxt = ordersByNext({0, 1, 2});
    cout << "| step | recursion | next_permutation |\n|---:|:---:|:---:|\n";
    for (size_t i = 0; i < rec.size(); ++i) cout << "| " << i + 1 << " | " << show(rec[i]) << " | " << show(nxt[i]) << " |\n";
    assert(rec == nxt);
    for (int m = 0; m <= 7; ++m) {
        vector<vector<int>> a;
        vector<int> o;
        vector<bool> u(m, false);
        searchOrders(m, o, u, a);
        vector<int> id(m);
        iota(id.begin(), id.end(), 0);
        assert(a == ordersByNext(id));
    }
    cout << "\nthe two methods give the same orders in the same sequence for every n from 0 to 7\n";
    auto twins = ordersByNext({1, 1, 2});
    cout << "\nitems 1 1 2: next_permutation gives " << twins.size() << " different orders: ";
    for (auto& t : twins) cout << "[" << show(t) << "] ";
    vector<vector<int>> labelled;
    vector<int> o2;
    vector<bool> u2(3, false);
    searchOrders(3, o2, u2, labelled);
    cout << "\nthe recursion above treats the two 1s as different items and gives " << labelled.size() << " orders\n";
    {
        int m = 8;
        vector<vector<bool>> dislike(m, vector<bool>(m, false));
        for (auto [a, b] : vector<pair<int, int>>{{0, 1}, {2, 3}, {4, 5}, {1, 6}, {3, 7}, {0, 4}}) dislike[a][b] = dislike[b][a] = true;
        long long good = 0, calls = 0;
        vector<int> row;
        vector<bool> taken(m, false);
        seat(m, dislike, row, taken, good, calls);
        assert(good == seatingsByTest(m, dislike));
        cout << "\n8 people, 6 pairs who dislike each other: " << good << " good rows out of 40320 orders; the building search visited "
             << calls << " nodes, the generate-and-test version looked at 40320 complete orders\n";
    }
    vector<vector<int>> d = {{0, 2, 9, 10}, {2, 0, 6, 4}, {9, 6, 0, 8}, {10, 4, 8, 0}};
    cout << "\n| route | length |\n|---|---:|\n";
    vector<int> r = {1, 2, 3};
    do {
        long long len = d[0][r[0]] + d[r[0]][r[1]] + d[r[1]][r[2]] + d[r[2]][0];
        cout << "| 0 " << show(r) << " 0 | " << len << " |\n";
    } while (next_permutation(r.begin(), r.end()));
    cout << "\nshortest tour: " << shortestTour(d) << "\n";
    assert(shortestTour(d) == 23);
}
