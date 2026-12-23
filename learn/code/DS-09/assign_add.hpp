#pragma once
#include <algorithm>
#include <limits>
#include <vector>

// Range assign and range add, with range sum and minimum. Array must not be empty.
// [region tag]
// A note says: first set everyone to `value` (only if `sets`), then add `add`.
struct Note {
    bool sets = false;
    long long value = 0;
    long long add = 0;
    bool empty() const { return !sets && add == 0; }
};

// One note that does the same as `older` followed by `newer`.
inline Note compose(Note newer, Note older) {
    if (newer.sets) return newer;  // a fresh "set" wipes out all history
    older.add += newer.add;        // otherwise the additions pile up
    return older;
}
// [endregion]

// [region apply]
struct AssignAddTree {
    struct Node {
        long long sum = 0, low = 0;
        Note pend;
    };
    static constexpr long long none = std::numeric_limits<long long>::max();
    int size;
    std::vector<Node> t;

    explicit AssignAddTree(const std::vector<long long>& values)
        : size(static_cast<int>(values.size())), t(4 * values.size()) {
        build(1, 0, size - 1, values);
    }

    void apply(int k, int len, Note note) {
        if (note.sets) {
            t[k].sum = note.value * len;
            t[k].low = note.value;
        }
        t[k].sum += note.add * len;
        t[k].low += note.add;
        t[k].pend = compose(note, t[k].pend);  // new note first, old note second
    }

    void push(int k, int lo, int mid, int hi) {
        if (t[k].pend.empty()) return;
        apply(2 * k, mid - lo + 1, t[k].pend);
        apply(2 * k + 1, hi - mid, t[k].pend);
        t[k].pend = Note{};
    }

    void pull(int k) {
        t[k].sum = t[2 * k].sum + t[2 * k + 1].sum;
        t[k].low = std::min(t[2 * k].low, t[2 * k + 1].low);
    }
// [endregion]

    void build(int k, int lo, int hi, const std::vector<long long>& values) {
        if (lo == hi) { t[k].sum = t[k].low = values[lo]; return; }
        int mid = lo + (hi - lo) / 2;
        build(2 * k, lo, mid, values);
        build(2 * k + 1, mid + 1, hi, values);
        pull(k);
    }

// [region ops]
    void assign(int left, int right, long long v) { change(1, 0, size - 1, left, right, {true, v, 0}); }
    void add(int left, int right, long long v) { change(1, 0, size - 1, left, right, {false, 0, v}); }
    long long sum(int left, int right) { return sum(1, 0, size - 1, left, right); }
    long long minimum(int left, int right) { return minimum(1, 0, size - 1, left, right); }

    void change(int k, int lo, int hi, int left, int right, Note note) {
        if (right < lo || hi < left) return;
        if (left <= lo && hi <= right) { apply(k, hi - lo + 1, note); return; }
        int mid = lo + (hi - lo) / 2;
        push(k, lo, mid, hi);
        change(2 * k, lo, mid, left, right, note);
        change(2 * k + 1, mid + 1, hi, left, right, note);
        pull(k);
    }

    long long sum(int k, int lo, int hi, int left, int right) {
        if (right < lo || hi < left) return 0;
        if (left <= lo && hi <= right) return t[k].sum;
        int mid = lo + (hi - lo) / 2;
        push(k, lo, mid, hi);
        return sum(2 * k, lo, mid, left, right) + sum(2 * k + 1, mid + 1, hi, left, right);
    }

    long long minimum(int k, int lo, int hi, int left, int right) {
        if (right < lo || hi < left) return none;
        if (left <= lo && hi <= right) return t[k].low;
        int mid = lo + (hi - lo) / 2;
        push(k, lo, mid, hi);
        return std::min(minimum(2 * k, lo, mid, left, right),
                        minimum(2 * k + 1, mid + 1, hi, left, right));
    }
};
// [endregion]
