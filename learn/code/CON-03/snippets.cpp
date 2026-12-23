// Snippets for CON-03 Debugging and testing. Each region is shown in the article; main() checks them.
#include <bits/stdc++.h>
using namespace std;

// [region dbg-macro]
// Printing helpers: they only exist when you compile with -DLOCAL, so the judge never sees them.
template <class A, class B> ostream& operator<<(ostream& os, const pair<A, B>& p);
template <class T> ostream& operator<<(ostream& os, const vector<T>& v);

template <class A, class B> ostream& operator<<(ostream& os, const pair<A, B>& p) {
    return os << "(" << p.first << ", " << p.second << ")";
}
template <class T> ostream& operator<<(ostream& os, const vector<T>& v) {
    os << "[";
    for (size_t i = 0; i < v.size(); ++i) os << (i ? ", " : "") << v[i];
    return os << "]";
}

#ifdef LOCAL
#define dbg(x) (cerr << #x << " = " << (x) << "\n")
#else
#define dbg(x) ((void)0)
#endif
// [endregion]

// [region stopwatch]
struct Stopwatch {
    chrono::steady_clock::time_point start = chrono::steady_clock::now();
    double seconds() const { return chrono::duration<double>(chrono::steady_clock::now() - start).count(); }
};
// [endregion]

// [region unique-sorted]
bool strictlyIncreasing(const vector<int>& v) {
    for (size_t i = 1; i < v.size(); ++i)
        if (v[i - 1] >= v[i]) return false;
    return true;
}

// Removes repeated values from a sorted vector.
vector<int> uniqueSorted(const vector<int>& sorted) {
    assert(is_sorted(sorted.begin(), sorted.end()));           // precondition
    vector<int> out;
    for (int x : sorted) {
        if (out.empty() || out.back() != x) out.push_back(x);
        assert(out.size() < 2 || out[out.size() - 2] < out.back());   // invariant, cheap: only the new end is compared
    }
    assert(out.size() <= sorted.size());                       // postcondition
    assert(strictlyIncreasing(out));                           // postcondition, checked once at the end
    return out;
}
// [endregion]

int main() {
    // dbg compiles to nothing without LOCAL
    vector<pair<int, int>> pv = {{1, 2}, {3, 4}};
    vector<int> iv = {5, 6};
    dbg(pv);
    dbg(iv);
    ostringstream text;
    text << pv << " " << iv;
    assert(text.str() == "[(1, 2), (3, 4)] [5, 6]");

    Stopwatch sw;
    assert(sw.seconds() >= 0.0);

    assert((uniqueSorted({1, 1, 2, 3, 3, 3}) == vector<int>{1, 2, 3}));
    assert(uniqueSorted({}).empty());
    assert((uniqueSorted({4}) == vector<int>{4}));

    cout << "snippets ok\n";
}
