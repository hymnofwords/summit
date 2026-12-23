// Prints the traces for CON-01.03: one small task, "Daily steps", in the three multiple-test formats.
// Each test case is one walker: the number of days k, then k step counts. Answer: the walker's total.
//   count   the first token says how many test cases follow
//   stop    test cases continue until a walker with k = 0, which is not a real test case
//   eof     test cases continue until the input ends
//   cases   the "count" format again, printing "Case #i: total" with a blank line between cases
// The input file holds the format name on the first line, then the test data.
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::string format;
    std::cin >> format;
    std::vector<std::string> log;          // one row per token read: what it was and what it meant
    std::vector<long long> answers;
    auto readWalker = [&](long long k) {   // reads the k step counts of one walker
        long long sum = 0;
        for (long long d = 1; d <= k; d++) {
            long long steps;
            std::cin >> steps;
            sum += steps;
            log.push_back(std::to_string(steps) + " | steps on day " + std::to_string(d));
        }
        answers.push_back(sum);
    };
    if (format == "count" || format == "cases") {
        long long t;
        std::cin >> t;
        log.push_back(std::to_string(t) + " | number of test cases");
        for (long long c = 1; c <= t; c++) {
            long long k;
            std::cin >> k;
            log.push_back(std::to_string(k) + " | test " + std::to_string(c) + ": number of days");
            readWalker(k);
        }
    } else if (format == "stop") {
        long long k, c = 0;
        while (std::cin >> k) {
            if (k == 0) { log.push_back("0 | the stop value: no more test cases"); break; }
            log.push_back(std::to_string(k) + " | test " + std::to_string(++c) + ": number of days");
            readWalker(k);
        }
    } else if (format == "eof") {
        long long k, c = 0;
        while (std::cin >> k) {                 // reading fails only when the input has ended
            log.push_back(std::to_string(k) + " | test " + std::to_string(++c) + ": number of days");
            readWalker(k);
        }
        log.push_back("(nothing) | reading failed: end of input, so the loop stops");
    }
    std::printf("| Token read | What it means |\n|---|---|\n");
    for (auto& row : log) std::printf("| %s |\n", row.c_str());
    std::printf("\nOutput:\n\n```output\n");
    for (size_t i = 0; i < answers.size(); i++) {
        if (format == "cases") {
            if (i > 0) std::printf("\n");     // a blank line BETWEEN cases, not after the last one
            std::printf("Case #%zu: %lld\n", i + 1, answers[i]);
        } else {
            std::printf("%lld\n", answers[i]);
        }
    }
    std::printf("```\n");
    return 0;
}
