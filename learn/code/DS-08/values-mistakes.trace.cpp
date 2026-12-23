// For each wrong counting method of DS-08.04, finds the smallest input where it disagrees with
// a direct count. Arrays and segment sets are tried exhaustively, smallest first; the
// leaderboard mistakes are tried on 200000 random small inputs (fixed seed), keeping the
// smallest failing one by number of players plus number of messages.
#include <algorithm>
#include <cstdio>
#include <functional>
#include <numeric>
#include <random>
#include <string>
#include <utility>
#include <vector>

using Arr = std::vector<long long>;
std::string show(const Arr& a) {
    std::string s = "{";
    for (size_t i = 0; i < a.size(); i++) s += (i ? ", " : "") + std::to_string(a[i]);
    return s + "}";
}

long long inversionsCountingEqual(const Arr& a) {   // counts earlier elements >= a[j]
    long long c = 0;
    for (size_t j = 0; j < a.size(); j++) for (size_t i = 0; i < j; i++) c += a[i] >= a[j];
    return c;
}
long long inversionsRight(const Arr& a) {
    long long c = 0;
    for (size_t j = 0; j < a.size(); j++) for (size_t i = 0; i < j; i++) c += a[i] > a[j];
    return c;
}

// Leaderboard: messages are (kind, x, y) with kind 0 = set, 1 = above, 2 = top.
struct Msg { int kind; long long x, y; };
std::vector<long long> boardAnswers(Arr score, const std::vector<Msg>& ms, int mistake) {
    // A direct version of the tally-board solution with one mistake switched on:
    // 1 = old score not removed, 2 = top k read from the bottom, 3 = only the starting scores get boxes,
    // 4 = "above" counts scores >= x.
    Arr values = score;
    if (mistake != 3) for (auto& m : ms) if (m.kind == 0) values.push_back(m.y);
    std::sort(values.begin(), values.end());
    values.erase(std::unique(values.begin(), values.end()), values.end());
    std::vector<long long> box(values.size(), 0);
    auto at = [&](long long s) { return (int)(std::lower_bound(values.begin(), values.end(), s) - values.begin()); };
    auto addMark = [&](long long s, int d) { int b = at(s); if (b < (int)box.size()) box[b] += d; };
    for (long long s : score) addMark(s, 1);
    std::vector<long long> out;
    int n = (int)score.size();
    for (auto& m : ms) {
        if (m.kind == 0) {
            if (mistake != 1) addMark(score[m.x], -1);
            score[m.x] = m.y;
            addMark(score[m.x], 1);
        } else if (m.kind == 1) {
            int first = mistake == 4 ? (int)(std::lower_bound(values.begin(), values.end(), m.x) - values.begin())
                                     : (int)(std::upper_bound(values.begin(), values.end(), m.x) - values.begin());
            long long c = 0;
            for (int b = first; b < (int)box.size(); b++) c += box[b];
            out.push_back(c);
        } else {
            long long k = mistake == 2 ? m.x : n - m.x + 1;
            long long run = 0;
            long long ans = -1;
            for (int b = 0; b < (int)box.size(); b++) { run += box[b]; if (run >= k) { ans = values[b]; break; } }
            out.push_back(ans);
        }
    }
    return out;
}
std::vector<long long> boardBrute(Arr score, const std::vector<Msg>& ms) {
    std::vector<long long> out;
    for (auto& m : ms) {
        if (m.kind == 0) score[m.x] = m.y;
        else if (m.kind == 1) { long long c = 0; for (auto v : score) c += v > m.x; out.push_back(c); }
        else { Arr t = score; std::sort(t.rbegin(), t.rend()); out.push_back(t[m.x - 1]); }
    }
    return out;
}
std::string showMsgs(const std::vector<Msg>& ms) {
    std::string s;
    for (auto& m : ms) {
        if (!s.empty()) s += "; ";
        if (m.kind == 0) s += "set " + std::to_string(m.x) + " " + std::to_string(m.y);
        else if (m.kind == 1) s += "above " + std::to_string(m.x);
        else s += "top " + std::to_string(m.x);
    }
    return s;
}
std::string showOut(const std::vector<long long>& o) {
    std::string s;
    for (auto v : o) s += (s.empty() ? "" : " ") + std::to_string(v);
    return s;
}

int main() {
    std::printf("| Mistake | Smallest input that breaks it | Wrong answer | Right answer |\n|---|---|---|---|\n");

    // Inversions: arrays of length 1..4 with values 0..2, in increasing order.
    {
        bool done = false;
        for (int len = 1; len <= 4 && !done; len++) {
            Arr a(len, 0);
            while (!done) {
                if (inversionsCountingEqual(a) != inversionsRight(a)) {
                    std::printf("| Counting earlier elements that are bigger **or equal** | %s | %lld | %lld |\n", show(a).c_str(), inversionsCountingEqual(a), inversionsRight(a));
                    done = true;
                    break;
                }
                int i = len - 1;
                while (i >= 0 && a[i] == 2) a[i--] = 0;
                if (i < 0) break;
                a[i]++;
            }
        }
    }

    // Nested segments: every pairing of the endpoints 0..2n-1 into n segments, n = 1..3.
    {
        bool done = false;
        for (int n = 1; n <= 3 && !done; n++) {
            std::vector<int> p(2 * n);
            std::iota(p.begin(), p.end(), 0);
            do {
                bool canonical = true;   // each segment written as (smaller, bigger), segments by left end
                for (int i = 0; i < n; i++) if (p[2 * i] > p[2 * i + 1]) canonical = false;
                for (int i = 0; i + 1 < n; i++) if (p[2 * i] > p[2 * i + 2]) canonical = false;
                if (!canonical) continue;
                long long right = 0, wrong = 0;
                for (int A = 0; A < n; A++) for (int B = 0; B < n; B++) {
                    if (p[2 * A] < p[2 * B] && p[2 * B + 1] < p[2 * A + 1]) right++;          // B inside A
                    if (p[2 * A] < p[2 * B] && p[2 * A + 1] < p[2 * B + 1]) wrong++;          // earlier, ends earlier
                }
                if (right != wrong) {
                    std::string s;
                    for (int i = 0; i < n; i++) s += (i ? " " : "") + std::string("[") + std::to_string(p[2 * i]) + ", " + std::to_string(p[2 * i + 1]) + "]";
                    std::printf("| Nested pairs: counting earlier segments that end **earlier** | %s | %lld | %lld |\n", s.c_str(), wrong, right);
                    done = true;
                    break;
                }
            } while (std::next_permutation(p.begin(), p.end()));
        }
    }

    // Leaderboard mistakes: random small inputs.
    const char* names[] = {"", "Leaderboard: the old score is not removed on \"set\"",
                           "Leaderboard: \"top k\" reads the k-th mark from the bottom",
                           "Leaderboard: only the starting scores get boxes",
                           "Leaderboard: \"above x\" starts at the first box >= x"};
    for (int mistake = 1; mistake <= 4; mistake++) {
        std::mt19937 rng(20261218 + mistake);
        int bestSize = 1 << 30;
        std::string bestText;
        for (int it = 0; it < 200000; it++) {
            int n = 1 + rng() % 3, q = 1 + rng() % 3;
            Arr score(n);
            for (auto& s : score) s = rng() % 3;
            std::vector<Msg> ms(q);
            for (auto& m : ms) {
                m.kind = rng() % 3;
                if (m.kind == 0) { m.x = rng() % n; m.y = rng() % 4; }
                else if (m.kind == 1) m.x = rng() % 4;
                else m.x = 1 + rng() % n;
            }
            auto w = boardAnswers(score, ms, mistake), r = boardBrute(score, ms);
            if (w != r && n + q < bestSize) {
                bestSize = n + q;
                bestText = "scores " + show(score) + "; " + showMsgs(ms) + " | " + showOut(w) + " | " + showOut(r);
            }
        }
        std::printf("| %s | %s |\n", names[mistake], bestText.c_str());
    }
    return 0;
}
