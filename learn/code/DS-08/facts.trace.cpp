// Checks the size and visit-count facts quoted in DS-08.01 and prints them as a table.
// 1. The recursive tree over n elements has exactly 2n - 1 nodes (every n up to 100000).
// 2. The largest node number used, for every n up to 100000: the first n where a vector of 2n
//    is too small, and the largest ratio (largest node number) / n.
// 3. Every range [l, r] of every array size up to 300: the most nodes one query visits on
//    one level, and the most "inside" nodes it uses on one level.
// 4. n = 200000 with 200000 random ranges (fixed seed): the most visits by one query.
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <random>
#include <vector>

// Height of the tree over len elements: the left half gets the extra element, so h = ceil(log2 len).
int height(long long len) { return len == 1 ? 0 : 1 + height((len + 1) / 2); }

// Largest node number in the subtree of node k over len elements, by full recursion (slow, for cross-checks).
long long largestSlow(long long k, long long len) {
    if (len == 1) return k;
    return std::max(largestSlow(2 * k, (len + 1) / 2), largestSlow(2 * k + 1, len / 2));
}

// The same in O(log len): the largest number sits on the deepest level, as far right as possible.
long long largestFast(long long k, long long len) {
    if (len == 1) return k;
    if (height(len / 2) == height(len) - 1) return largestFast(2 * k + 1, len / 2);  // right half reaches the bottom
    return largestFast(2 * k, (len + 1) / 2);
}

std::vector<int> visitsOnLevel, insideOnLevel;
int totalVisits;
void query(int lo, int hi, int l, int r, int depth) {
    visitsOnLevel[depth]++;
    totalVisits++;
    if (r < lo || hi < l) return;
    if (l <= lo && hi <= r) { insideOnLevel[depth]++; return; }
    int mid = lo + (hi - lo) / 2;
    query(lo, mid, l, r, depth + 1);
    query(mid + 1, hi, l, r, depth + 1);
}

int main() {
    const int N = 100000;

    // 1. Node count: count(len) = 1 + count(left half) + count(right half).
    std::vector<long long> count(N + 1);
    count[1] = 1;
    for (int len = 2; len <= N; len++) count[len] = 1 + count[(len + 1) / 2] + count[len / 2];
    bool always = true;
    for (int n = 1; n <= N; n++) always = always && count[n] == 2LL * n - 1;

    // 2. Largest node number.
    for (int n = 1; n <= 2000; n++) assert(largestFast(1, n) == largestSlow(1, n));
    int firstTooSmall = -1;
    long long largestAtFirst = 0;
    double bestRatio = 0;
    int bestN = 0;
    long long largestAtBest = 0;
    for (int n = 1; n <= N; n++) {
        long long big = largestFast(1, n);
        if (firstTooSmall < 0 && big >= 2LL * n) { firstTooSmall = n; largestAtFirst = big; }
        double ratio = (double)big / n;
        if (ratio > bestRatio) { bestRatio = ratio; bestN = n; largestAtBest = big; }
    }

    // 3. Every range of every size up to 300.
    int worstVisits = 0, worstInside = 0;
    for (int n = 1; n <= 300; n++)
        for (int l = 0; l < n; l++)
            for (int r = l; r < n; r++) {
                visitsOnLevel.assign(20, 0);
                insideOnLevel.assign(20, 0);
                totalVisits = 0;
                query(0, n - 1, l, r, 0);
                worstVisits = std::max(worstVisits, *std::max_element(visitsOnLevel.begin(), visitsOnLevel.end()));
                worstInside = std::max(worstInside, *std::max_element(insideOnLevel.begin(), insideOnLevel.end()));
            }

    // 4. Random ranges on a big array.
    const int big = 200000;
    std::mt19937 rng(20261218);
    int mostVisits = 0;
    for (int t = 0; t < 200000; t++) {
        int l = (int)(rng() % big), r = (int)(rng() % big);
        if (l > r) std::swap(l, r);
        visitsOnLevel.assign(20, 0);
        insideOnLevel.assign(20, 0);
        totalVisits = 0;
        query(0, big - 1, l, r, 0);
        mostVisits = std::max(mostVisits, totalVisits);
    }

    std::printf("| Fact | Checked on | Result |\n|---|---|---|\n");
    std::printf("| Number of nodes = 2n - 1 | every n from 1 to %d | %s |\n", N, always ? "true for every n" : "FALSE");
    std::printf("| First n where a vector of 2n is too small | every n from 1 to %d | n = %d, largest node number %lld |\n", N, firstTooSmall, largestAtFirst);
    std::printf("| Largest (largest node number) / n | every n from 1 to %d | %.2f, at n = %d (node %lld) |\n", N, bestRatio, bestN, largestAtBest);
    std::printf("| Most nodes visited on one level by one query | every [l, r] of every n from 1 to 300 | %d |\n", worstVisits);
    std::printf("| Most inside nodes used on one level by one query | every [l, r] of every n from 1 to 300 | %d |\n", worstInside);
    std::printf("| Tree height for n = %d | | %d levels below the root |\n", big, height(big));
    std::printf("| Most visits by one query, n = %d | %d random ranges | %d |\n", big, 200000, mostVisits);
    return 0;
}
