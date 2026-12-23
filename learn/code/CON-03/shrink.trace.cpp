// Stress test a fast solution against a brute force, then shrink the first failing case.
#include <bits/stdc++.h>
using namespace std;

struct Test { vector<int> a; int k; };

// [region pair-solutions]
long long pairsBrute(const Test& t) {                  // checks every pair: slow but easy to trust
    long long count = 0;
    for (size_t i = 0; i < t.a.size(); ++i)
        for (size_t j = i + 1; j < t.a.size(); ++j)
            if (t.a[i] + t.a[j] == t.k) ++count;
    return count;
}

long long pairsFast(const Test& t) {                   // one pass with a map: has a bug
    map<int, long long> seen;
    long long count = 0;
    for (int x : t.a) {
        ++seen[x];                                     // inserted before the lookup: the bug
        auto it = seen.find(t.k - x);
        if (it != seen.end()) count += it->second;
    }
    return count;
}
// [endregion]

// [region stress-loop]
Test randomTest(mt19937& rng) {                        // small sizes and small values: many collisions
    Test t;
    int n = rng() % 8 + 1;
    for (int i = 0; i < n; ++i) t.a.push_back(rng() % 6);
    t.k = rng() % 11;
    return t;
}

bool fails(const Test& t) { return pairsFast(t) != pairsBrute(t); }

int findFailure(Test& found, int tries, unsigned seed) {   // returns the number of the first failing test, or 0
    mt19937 rng(seed);
    for (int test = 1; test <= tries; ++test) {
        Test t = randomTest(rng);
        if (fails(t)) { found = t; return test; }
    }
    return 0;
}
// [endregion]

// [region shrink]
Test shrink(Test t, vector<string>& log) {             // keep any change that still fails
    bool changed = true;
    while (changed) {
        changed = false;
        for (size_t i = 0; i < t.a.size() && t.a.size() > 1; ++i) {      // try removing each element
            Test smaller = t;
            smaller.a.erase(smaller.a.begin() + i);
            if (fails(smaller)) { t = smaller; changed = true; log.push_back("removed element " + to_string(i)); break; }
        }
        for (size_t i = 0; i < t.a.size() && !changed; ++i) {            // try lowering each value
            if (t.a[i] == 0) continue;
            Test smaller = t;
            --smaller.a[i];
            if (fails(smaller)) { t = smaller; changed = true; log.push_back("lowered element " + to_string(i)); }
        }
    }
    return t;
}
// [endregion]

string show(const Test& t) {
    string s = "k = " + to_string(t.k) + ", a =";
    for (int x : t.a) s += " " + to_string(x);
    return s;
}

int main() {
    Test found;
    int number = findFailure(found, 1000, 12345);
    cout << "First failing test: number " << number << "\n\n";
    cout << "| | input | brute | fast |\n|---|---|---:|---:|\n";
    cout << "| found | " << show(found) << " | " << pairsBrute(found) << " | " << pairsFast(found) << " |\n";
    vector<string> log;
    Test small = shrink(found, log);
    cout << "| shrunk | " << show(small) << " | " << pairsBrute(small) << " | " << pairsFast(small) << " |\n\n";
    cout << "Shrinking took " << log.size() << " steps: " << found.a.size() << " numbers became " << small.a.size() << ".\n";
}
