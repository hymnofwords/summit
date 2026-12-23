// booking: a diary of non-overlapping bookings [l, r). Operations:
//   B l r : book [l, r) if it overlaps nothing booked, print 1, else print 0
//   C l   : cancel the booking that starts at l, print 1 if there was one, else 0
//   W t   : print "l r" of the booking that covers time t, or -1
#include <bits/stdc++.h>
using namespace std;

// [region solve]
map<int, int> diary;                       // start -> end (end not included)

bool tryBook(int l, int r) {
    auto next = diary.lower_bound(l);      // first booking starting at l or later
    if (next != diary.end() && next->first < r) return false;          // it starts before we end
    if (next != diary.begin() && prev(next)->second > l) return false; // the one before ends after we start
    diary[l] = r;
    return true;
}
bool cancel(int l) { return diary.erase(l) == 1; }

// Which booking covers time t? The one that starts at the latest time <= t, if it has not ended yet.
bool covering(int t, int& l, int& r) {
    auto it = diary.upper_bound(t);        // first booking starting after t
    if (it == diary.begin()) return false;
    --it;
    if (it->second <= t) return false;
    l = it->first;
    r = it->second;
    return true;
}
// [endregion]

int main() {
    int q;
    scanf("%d", &q);
    while (q--) {
        char op;
        scanf(" %c", &op);
        if (op == 'B') {
            int l, r;
            scanf("%d %d", &l, &r);
            printf("%d\n", tryBook(l, r) ? 1 : 0);
        } else if (op == 'C') {
            int l;
            scanf("%d", &l);
            printf("%d\n", cancel(l) ? 1 : 0);
        } else {
            int t, l, r;
            scanf("%d", &t);
            if (covering(t, l, r)) printf("%d %d\n", l, r);
            else puts("-1");
        }
    }
}
