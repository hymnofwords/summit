// GRD-01.03 and GRD-01.04: sort both sides, then pair smallest with smallest, or largest with smallest.
#include <bits/stdc++.h>
using namespace std;

// [region kennels]
// Dogs have sizes, kennels have capacities. A dog fits a kennel with capacity >= its size; a kennel holds one dog.
// House as many dogs as possible. Sort both lists. Take the smallest dog and the smallest kennel that fits it.
int dogsHoused(vector<int> dogs, vector<int> kennels) {
    sort(dogs.begin(), dogs.end());
    sort(kennels.begin(), kennels.end());
    int housed = 0;
    size_t k = 0;
    for (int dog : dogs) {
        while (k < kennels.size() && kennels[k] < dog) ++k;      // this kennel is too small for this dog, and every later dog
        if (k == kennels.size()) break;
        ++housed;                                                // smallest kennel that fits goes to the smallest dog left
        ++k;
    }
    return housed;
}
// [endregion]

// [region min-max-pairs]
// An even number of tasks must be paired up, two to a worker. A worker's load is the sum of the pair.
// Make the heaviest load as small as possible: pair the largest with the smallest, the next largest with the next smallest...
long long smallestHeaviestLoad(vector<long long> tasks) {
    sort(tasks.begin(), tasks.end());
    long long heaviest = 0;
    for (size_t i = 0; i < tasks.size() / 2; ++i)
        heaviest = max(heaviest, tasks[i] + tasks[tasks.size() - 1 - i]);
    return heaviest;
}
// [endregion]

static int bruteHoused(const vector<int>& dogs, const vector<int>& kennels) {
    int best = 0, n = dogs.size(), m = kennels.size();
    vector<int> used(m, 0);
    function<void(int, int)> go = [&](int d, int housed) {
        best = max(best, housed);
        if (d == n) return;
        go(d + 1, housed);                                       // leave this dog out
        for (int k = 0; k < m; ++k)
            if (!used[k] && kennels[k] >= dogs[d]) { used[k] = 1; go(d + 1, housed + 1); used[k] = 0; }
    };
    go(0, 0);
    return best;
}

static long long brutePairs(vector<long long> tasks) {
    sort(tasks.begin(), tasks.end());
    long long best = LLONG_MAX;
    do {
        long long heaviest = 0;
        for (size_t i = 0; i < tasks.size(); i += 2) heaviest = max(heaviest, tasks[i] + tasks[i + 1]);
        best = min(best, heaviest);
    } while (next_permutation(tasks.begin(), tasks.end()));
    return best;
}

int main() {
    vector<int> dogs = {30, 12, 20, 45, 18}, kennels = {25, 15, 50, 20, 10, 35};
    vector<int> sd = dogs, sk = kennels;
    sort(sd.begin(), sd.end());
    sort(sk.begin(), sk.end());
    cout << "dogs sorted:";
    for (int d : sd) cout << ' ' << d;
    cout << "\nkennels sorted:";
    for (int k : sk) cout << ' ' << k;
    cout << "\n\n| dog | kennel tried | result |\n|---:|---:|---|\n";
    size_t k = 0;
    int housed = 0;
    for (int dog : sd) {
        while (k < sk.size() && sk[k] < dog) { cout << "| " << dog << " | " << sk[k] << " | too small, skip |\n"; ++k; }
        if (k == sk.size()) { cout << "| " << dog << " | none left | not housed |\n"; break; }
        cout << "| " << dog << " | " << sk[k] << " | housed |\n";
        ++housed; ++k;
    }
    cout << "\ndogs housed: " << housed << "\n\n";
    assert(housed == dogsHoused(dogs, kennels) && housed == 5);

    mt19937 rng(14);
    for (int t = 0; t < 400; ++t) {
        int n = rng() % 6, m = rng() % 6;
        vector<int> d(n), kn(m);
        for (int& x : d) x = 1 + rng() % 9;
        for (int& x : kn) x = 1 + rng() % 9;
        assert(dogsHoused(d, kn) == bruteHoused(d, kn));
    }
    cout << "checked against a search over every assignment on 400 random small cases\n\n";

    vector<long long> tasks = {9, 2, 7, 4, 8, 3};
    vector<long long> st = tasks;
    sort(st.begin(), st.end());
    cout << "tasks sorted: 2 3 4 7 8 9\n\n| pairing rule | pairs | heaviest load |\n|---|---|---:|\n";
    cout << "| largest with smallest | (2,9) (3,8) (4,7) | " << smallestHeaviestLoad(tasks) << " |\n";
    cout << "| neighbours in sorted order | (2,3) (4,7) (8,9) | " << max({2 + 3, 4 + 7, 8 + 9}) << " |\n";
    cout << "| first half with second half, in order | (2,7) (3,8) (4,9) | " << max({2 + 7, 3 + 8, 4 + 9}) << " |\n\n";
    assert(smallestHeaviestLoad(tasks) == 11 && brutePairs(tasks) == 11);
    for (int t = 0; t < 300; ++t) {
        int n = 2 * (1 + rng() % 4);
        vector<long long> v(n);
        for (auto& x : v) x = 1 + rng() % 20;
        assert(smallestHeaviestLoad(v) == brutePairs(v));
    }
    cout << "largest-with-smallest agrees with a search over every pairing on 300 random cases\n";
}
