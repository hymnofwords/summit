// kth: n numbers and k. Print the k-th smallest (k counts from 1), with a randomised quickselect.
#include <bits/stdc++.h>
using namespace std;

// [region solve]
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());   // a different seed on every run

int kthSmallest(vector<int> a, int k) {                   // 1 <= k <= size
    int lo = 0, hi = (int)a.size() - 1;                    // the k-th smallest is inside a[lo..hi]
    while (true) {
        int pivot = a[lo + (int)(rng() % (hi - lo + 1))];  // a random pivot: no input can aim at it
        int lt = lo, i = lo, gt = hi;                      // three groups: < pivot, == pivot, > pivot
        while (i <= gt) {
            if (a[i] < pivot) swap(a[lt++], a[i++]);
            else if (a[i] > pivot) swap(a[i], a[gt--]);
            else ++i;
        }
        // now a[lo..lt-1] < pivot, a[lt..gt] == pivot, a[gt+1..hi] > pivot
        if (k - 1 < lt) hi = lt - 1;
        else if (k - 1 > gt) lo = gt + 1;
        else return pivot;
    }
}
// [endregion]

int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    vector<int> a(n);
    for (int& x : a) scanf("%d", &x);
    printf("%d\n", kthSmallest(a, k));
}
