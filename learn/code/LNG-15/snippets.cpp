#include <bits/stdc++.h>
using namespace std;

// [region sort-forms]
void sortForms() {
    vector<int> v{4, 2, 5, 3, 5, 8, 3};
    sort(v.begin(), v.end());                    // 2 3 3 4 5 5 8

    vector<int> part{9, 4, 7, 1, 8};
    sort(part.begin(), part.begin() + 3);        // only the first three: 4 7 9 1 8
    assert((part == vector<int>{4, 7, 9, 1, 8}));

    int a[] = {3, 1, 2, 0};
    sort(a, a + 4);                              // a plain array: start, and one past the end

    string word = "monkey";
    sort(word.begin(), word.end());              // "ekmnoy"
    assert(word == "ekmnoy");

    ranges::sort(v);                             // C++20: the whole container, no iterators
    assert(is_sorted(v.begin(), v.end()) && is_sorted(a, a + 4));
}
// [endregion]

// [region anagram-key]
int largestGroup(vector<string> words) {         // words with the same letters form a group
    for (string& w : words) sort(w.begin(), w.end());     // "listen" and "silent" become "eilnst"
    sort(words.begin(), words.end());            // equal keys now stand side by side
    int best = 0, run = 0;
    for (size_t i = 0; i < words.size(); ++i) {
        run = (i > 0 && words[i] == words[i - 1]) ? run + 1 : 1;
        best = max(best, run);
    }
    return best;
}
// [endregion]

// [region median]
int lowerMedian(vector<int> a) {                 // a copy: the caller's order is untouched
    sort(a.begin(), a.end());
    return a[(a.size() - 1) / 2];
}
// [endregion]

// [region reverse-forms]
void reverseForms() {
    vector<int> a{4, 1, 3}, b = a, c = a, d = a;
    sort(a.begin(), a.end(), greater<>());       // the rule "greater first"
    sort(b.rbegin(), b.rend());                  // increasing, but written from the back
    sort(c.begin(), c.end());                    // increasing ...
    reverse(c.begin(), c.end());                 // ... then turned round
    ranges::sort(d, greater<>());                // C++20
    assert((a == vector<int>{4, 3, 1}) && a == b && a == c && a == d);
}
// [endregion]

// [region top-sum]
long long topSum(vector<int> a, int k) {         // sum of the k largest values, 0 <= k <= n
    sort(a.begin(), a.end(), greater<>());
    return accumulate(a.begin(), a.begin() + k, 0LL);
}
// [endregion]

// [region lambda-basic]
struct Film {
    string title;
    int year, minutes;
};

void byLength(vector<Film>& films) {
    sort(films.begin(), films.end(), [](const Film& a, const Film& b) {
        if (a.minutes != b.minutes) return a.minutes < b.minutes;   // short films first
        return a.title < b.title;                                   // then by title
    });
}
// [endregion]

// [region lambda-capture]
vector<int> nearestFirst(const vector<int>& a, int target) {   // positions, nearest value first
    vector<int> order(a.size());
    iota(order.begin(), order.end(), 0);                       // 0, 1, 2, ...
    sort(order.begin(), order.end(), [&](int i, int j) {
        long long di = abs((long long)a[i] - target), dj = abs((long long)a[j] - target);
        if (di != dj) return di < dj;
        return i < j;                                          // equally near: earlier position first
    });
    return order;
}
// [endregion]

// [region projection]
void byYear(vector<Film>& films) {
    ranges::sort(films, {}, &Film::year);             // increasing year
}
void newestFirst(vector<Film>& films) {
    ranges::sort(films, greater<>(), &Film::year);    // decreasing year
}
// [endregion]

// [region concat]
string largestJoin(vector<string> parts) {            // join all numbers into the largest one
    sort(parts.begin(), parts.end(), [](const string& a, const string& b) {
        return a + b > b + a;                         // which of the two orders reads larger?
    });
    if (parts[0] == "0") return "0";                  // all parts are zero
    string res;
    for (const string& p : parts) res += p;
    return res;
}
// [endregion]

// [region rule-check]
template <class T, class Less>
bool ruleIsValid(const vector<T>& s, Less less) {     // s: a few sample values
    for (const T& a : s) {
        if (less(a, a)) return false;                                        // 1: never before itself
        for (const T& b : s) {
            if (less(a, b) && less(b, a)) return false;                      // 2: not both ways
            for (const T& c : s) {
                if (less(a, b) && less(b, c) && !less(a, c)) return false;   // 3: chains hold
                bool ab = !less(a, b) && !less(b, a), bc = !less(b, c) && !less(c, b);
                bool ac = !less(a, c) && !less(c, a);
                if (ab && bc && !ac) return false;                           // 4: ties form groups
            }
        }
    }
    return true;
}
// [endregion]

// [region stable-basic]
struct Entry {
    string name;
    int grade;
};

void byGrade(vector<Entry>& list) {                   // equal grades keep their order
    stable_sort(list.begin(), list.end(), [](const Entry& a, const Entry& b) {
        return a.grade > b.grade;
    });
}
// [endregion]

// [region stable-index]
vector<int> orderByGrade(const vector<int>& grade) {  // the same order without stable_sort
    vector<int> id(grade.size());
    iota(id.begin(), id.end(), 0);
    sort(id.begin(), id.end(), [&](int i, int j) {
        if (grade[i] != grade[j]) return grade[i] > grade[j];
        return i < j;                                 // the old position breaks ties
    });
    return id;
}
// [endregion]

// [region runs]
vector<pair<int, int>> countValues(vector<int> a) {   // pairs (value, how often)
    sort(a.begin(), a.end());
    vector<pair<int, int>> res;
    for (size_t i = 0; i < a.size();) {
        size_t j = i;
        while (j < a.size() && a[j] == a[i]) ++j;     // j stops at the first different value
        res.push_back({a[i], (int)(j - i)});
        i = j;                                        // the next block starts here
    }
    return res;
}
// [endregion]

// [region closest]
long long smallestGap(vector<long long> a) {          // at least two values
    sort(a.begin(), a.end());
    long long best = a[1] - a[0];
    for (size_t i = 2; i < a.size(); ++i) best = min(best, a[i] - a[i - 1]);
    return best;
}
// [endregion]

// [region unique]
void keepDifferent(vector<int>& a) {
    sort(a.begin(), a.end());
    a.erase(unique(a.begin(), a.end()), a.end());     // unique moves, erase cuts off the rest
}
// [endregion]

// [region compress]
vector<int> ranks(const vector<int>& a) {             // smallest value gets 0, equal values share
    vector<int> sorted = a;
    sort(sorted.begin(), sorted.end());
    sorted.erase(unique(sorted.begin(), sorted.end()), sorted.end());
    vector<int> res;
    for (int x : a) res.push_back(int(lower_bound(sorted.begin(), sorted.end(), x) - sorted.begin()));
    return res;
}
// [endregion]

int main() {
    sortForms();
    reverseForms();
    assert(largestGroup({"listen", "tea", "silent", "eat", "enlist"}) == 3 && largestGroup({}) == 0);
    assert(lowerMedian({5, 1, 4}) == 4 && lowerMedian({5, 1, 4, 2}) == 2);
    assert(topSum({2, 9, 4, 7}, 2) == 16 && topSum({1}, 0) == 0);
    vector<Film> f{{"Up", 2009, 96}, {"Dune", 2021, 155}, {"Big", 1988, 104}, {"Coco", 2017, 104}};
    byLength(f);
    assert(f[0].title == "Up" && f[1].title == "Big" && f[2].title == "Coco" && f[3].title == "Dune");
    byYear(f);
    assert(f[0].title == "Big" && f[3].title == "Dune");
    newestFirst(f);
    assert(f[0].title == "Dune" && f[3].title == "Big");
    assert((nearestFirst({10, 3, 7, 5}, 6) == vector<int>{2, 3, 1, 0}));
    assert(largestJoin({"3", "30", "34", "5", "9"}) == "9534330" && largestJoin({"0", "0"}) == "0");
    vector<int> s{1, 2, 3, 4, 5};
    assert(ruleIsValid(s, less<>()) && ruleIsValid(s, greater<>()));
    assert(!ruleIsValid(s, [](int a, int b) { return a <= b; }));
    assert(!ruleIsValid(s, [](int a, int b) { return a + 1 < b; }));     // ties do not form groups
    assert(ruleIsValid(s, [](int a, int b) { return a % 3 < b % 3; }));
    vector<Entry> e{{"ann", 2}, {"bob", 5}, {"cid", 2}, {"dee", 5}};
    byGrade(e);
    assert(e[0].name == "bob" && e[1].name == "dee" && e[2].name == "ann" && e[3].name == "cid");
    assert((orderByGrade({2, 5, 2, 5}) == vector<int>{1, 3, 0, 2}));
    assert((countValues({3, 1, 3, 2, 3}) == vector<pair<int, int>>{{1, 1}, {2, 1}, {3, 3}}) && countValues({}).empty());
    assert(smallestGap({10, 3, 18, 7}) == 3);
    vector<int> u{4, 2, 4, 2, 9};
    keepDifferent(u);
    assert((u == vector<int>{2, 4, 9}));
    assert((ranks({40, 10, 40, 25}) == vector<int>{2, 0, 2, 1}));
    cout << "snippets ok\n";
}
