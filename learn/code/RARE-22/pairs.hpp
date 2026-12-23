#pragma once
#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdint>
#include <vector>

using Word = std::uint64_t;

// [region layout]
// Every item gets a kind number 0, 1, 2 ... . Kind v owns the positions
// start[v] .. start[v + 1] - 1, one for each copy of v in the whole log.
struct Layout {
    std::vector<int> kind, start;
};

inline Layout layout(const std::vector<int>& log) {
    std::vector<int> values = log;
    std::sort(values.begin(), values.end());
    values.erase(std::unique(values.begin(), values.end()), values.end());
    Layout out;
    out.start.assign(values.size() + 1, 0);
    for (int value : log) {
        int v = int(std::lower_bound(values.begin(), values.end(), value) - values.begin());
        out.kind.push_back(v);
        ++out.start[v + 1];                      // count the copies of v
    }
    for (std::size_t v = 1; v < out.start.size(); ++v) out.start[v] += out.start[v - 1];
    return out;
}
// [endregion]

// [region window]
// The bitset of one moving window. The c copies of kind v inside the window
// always fill the first c positions of that kind.
struct Window {
    const Layout& plan;
    std::vector<int> copies;
    std::vector<Word> bits;

    explicit Window(const Layout& p)
        : plan(p), copies(p.start.size() - 1, 0), bits((p.kind.size() + 63) / 64, 0) {}

    void add(int item) {
        int v = plan.kind[item];
        int spot = plan.start[v] + copies[v]++;  // first empty position
        bits[spot / 64] |= Word{1} << (spot % 64);
    }
    void remove(int item) {
        int v = plan.kind[item];
        int spot = plan.start[v] + --copies[v];  // last filled position
        bits[spot / 64] &= ~(Word{1} << (spot % 64));
    }
};
// [endregion]

struct Question { int l1, r1, l2, r2; };        // two windows, 0-based, inclusive

// [region solve]
// How many items of window 1 can be paired with an equal item of window 2?
// At most `batch` photographs of a window are held at the same time.
inline std::vector<int> common_items(const std::vector<int>& log,
                                     const std::vector<Question>& asked, int batch) {
    Layout plan = layout(log);
    std::vector<int> answer(asked.size());
    int n = int(log.size()), q = int(asked.size());
    for (int from = 0; from < q; from += batch) {
        int size = std::min(batch, q - from);
        struct Visit { int l, r, id; };
        std::vector<Visit> visits;               // two visits for every question
        for (int i = 0; i < size; ++i) {
            const Question& a = asked[from + i];
            visits.push_back({a.l1, a.r1, i});
            visits.push_back({a.l2, a.r2, i});
        }
        int block = std::max(1, int(n / std::sqrt(2.0 * size)));
        std::sort(visits.begin(), visits.end(), [&](const Visit& x, const Visit& y) {
            int bx = x.l / block, by = y.l / block;
            if (bx != by) return bx < by;
            return bx % 2 == 0 ? x.r < y.r : x.r > y.r;
        });
        Window now(plan);                        // a fresh, empty window
        std::vector<std::vector<Word>> photo(size);
        int left = 0, right = -1;
        for (const Visit& t : visits) {
            while (left > t.l) now.add(--left);  // grow first, then shrink
            while (right < t.r) now.add(++right);
            while (left < t.l) now.remove(left++);
            while (right > t.r) now.remove(right--);
            if (photo[t.id].empty()) {           // first window of this question
                photo[t.id] = now.bits;
            } else {                             // second one: compare and discard
                int total = 0;
                for (std::size_t w = 0; w < now.bits.size(); ++w)
                    total += std::popcount(photo[t.id][w] & now.bits[w]);
                answer[from + t.id] = total;
                std::vector<Word>().swap(photo[t.id]);
            }
        }
    }
    return answer;
}
// [endregion]
