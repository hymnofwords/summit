// Prints the traces for ADH-01.05. The input names the part:
//   stamps    stamps of 1, 7 and 10: greedy count against the true fewest count for amounts 1..20
//   product   tries every array of length 2..4 with values -3..3 against the rule "multiply the two largest"
//   estimate  how long brute forces take at about 10^8 simple steps per second
#include <algorithm>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

long long ruleTwoLargest(std::vector<long long> a) {
    std::sort(a.begin(), a.end());
    return a[a.size() - 1] * a[a.size() - 2];
}
long long bruteBest(const std::vector<long long>& a) {
    long long best = a[0] * a[1];
    for (size_t i = 0; i < a.size(); i++)
        for (size_t j = i + 1; j < a.size(); j++) best = std::max(best, a[i] * a[j]);
    return best;
}
std::string show(const std::vector<long long>& a) {
    std::string s = "[";
    for (size_t i = 0; i < a.size(); i++) s += (i ? ", " : "") + std::to_string(a[i]);
    return s + "]";
}

int main() {
    std::string part;
    std::cin >> part;
    if (part == "stamps") {
        std::vector<int> stamps = {10, 7, 1};
        int N = 20;
        std::vector<int> best(N + 1, 1 << 30);
        best[0] = 0;
        for (int v = 1; v <= N; v++)
            for (int s : stamps) if (s <= v) best[v] = std::min(best[v], best[v - s] + 1);
        int first = -1;
        std::printf("| Amount | Greedy (largest stamp first) | Fewest stamps (try everything) |\n|---:|---|---:|\n");
        for (int v = 1; v <= N; v++) {
            int left = v, used = 0;
            std::string how;
            for (int s : stamps) while (left >= s) { left -= s; used++; how += (how.empty() ? "" : "+") + std::to_string(s); }
            if (used != best[v] && first < 0) first = v;
            std::printf("| %d | %d (%s)%s | %d |\n", v, used, how.c_str(), used != best[v] ? " WRONG" : "", best[v]);
        }
        std::printf("\nFirst amount where greedy is wrong: %d.\n", first);
    } else if (part == "product") {
        long long tried = 0, failing = 0;
        std::vector<long long> firstFail, simplest;
        long long simplestWeight = 1 << 30;
        for (int len = 2; len <= 4; len++) {
            int total = 1;
            for (int i = 0; i < len; i++) total *= 7;
            for (int code = 0; code < total; code++) {
                std::vector<long long> a(len);
                int c = code;
                for (int i = len - 1; i >= 0; i--) { a[i] = c % 7 - 3; c /= 7; }
                tried++;
                if (ruleTwoLargest(a) != bruteBest(a)) {
                    failing++;
                    if (firstFail.empty()) firstFail = a;
                    long long w = 0;
                    for (long long x : a) w += x < 0 ? -x : x;
                    if (w < simplestWeight || (w == simplestWeight && a.size() < simplest.size())) { simplestWeight = w; simplest = a; }
                }
            }
        }
        std::printf("Arrays tried: %lld. Arrays where the rule is wrong: %lld.\n\n", tried, failing);
        std::printf("| Array | Rule: two largest | True best |\n|---|---:|---:|\n");
        std::printf("| %s (first failure found) | %lld | %lld |\n", show(firstFail).c_str(), ruleTwoLargest(firstFail), bruteBest(firstFail));
        std::printf("| %s (smallest numbers) | %lld | %lld |\n", show(simplest).c_str(), ruleTwoLargest(simplest), bruteBest(simplest));
    } else if (part == "estimate") {
        std::printf("| Brute force | Steps | Time at 10^8 steps per second |\n|---|---:|---|\n");
        long double f = 1;
        for (int n = 1; n <= 22; n++) {
            f *= n;
            if (n == 10 || n == 12 || n == 15 || n == 20 || n == 22) {
                long double sec = f / 1e8L;
                char buf[64];
                if (sec < 60) std::snprintf(buf, sizeof buf, "%.2Lf seconds", sec);
                else if (sec < 86400.0L * 365) std::snprintf(buf, sizeof buf, "%.1Lf days", sec / 86400);
                else std::snprintf(buf, sizeof buf, "%.3Lg years", sec / (86400.0L * 365));
                std::printf("| all orders of %d items (%d!) | %.4Lg | %s |\n", n, n, f, buf);
            }
        }
        for (long long n : {5000LL, 200000LL}) {
            long double p = (long double)n * (n - 1) / 2;
            std::printf("| all pairs of %lld items | %.4Lg | %.2Lf seconds |\n", n, p, p / 1e8L);
        }
    }
    return 0;
}
