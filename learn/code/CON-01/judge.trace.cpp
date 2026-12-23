// Prints the judge simulations for CON-01.01 and CON-01.05.
// The judge below does what a real one does, in miniature: for each test it feeds the input to the
// contestant's program, takes what the program printed, and compares it with the author's answer
// word by word (token by token). Three contestant programs are built in as functions.
// The input line names the program and the judging style:
//   <good|prompt|border> <first|all>
//   first = stop at the first failed test (Codeforces, Kattis); all = run every test (CSES).
#include <cstdio>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// Three versions of a solution to "Cinema tickets".
std::string solveGood(const std::string& input) {
    std::istringstream in(input);
    int n, total = 0;
    in >> n;
    for (int i = 0; i < n; i++) { int a; in >> a; total += a < 12 ? 5 : (a < 65 ? 9 : 6); }
    return std::to_string(total) + "\n";
}
std::string solvePrompt(const std::string& input) {      // asks politely, like a program for a person
    return "Enter n: Total: " + solveGood(input);
}
std::string solveBorder(const std::string& input) {      // wrote "age > 65" for seniors: 65 pays the adult price
    std::istringstream in(input);
    int n, total = 0;
    in >> n;
    for (int i = 0; i < n; i++) { int a; in >> a; total += a < 12 ? 5 : (a > 65 ? 6 : 9); }
    return std::to_string(total) + "\n";
}

std::vector<std::string> tokens(const std::string& s) {
    std::istringstream in(s);
    std::vector<std::string> t;
    std::string w;
    while (in >> w) t.push_back(w);
    return t;
}
std::string oneLine(const std::string& s) {               // shows a multi-line text on one table row
    std::string r;
    for (char c : s) r += (c == '\n') ? std::string(" / ") : std::string(1, c);
    while (r.size() >= 3 && r.substr(r.size() - 3) == " / ") r.erase(r.size() - 3);
    return r;
}

int main() {
    std::string who, style;
    std::cin >> who >> style;
    // The tests: test 1 is the sample shown in the statement; tests 2 to 4 are hidden.
    std::vector<std::string> tests = {"3\n8 30 70\n", "1\n12\n", "4\n65 64 11 0\n", "2\n120 65\n"};
    std::vector<std::string> answers;
    for (auto& t : tests) answers.push_back(solveGood(t));   // the author's answers
    std::printf("Program: %s. Judging style: %s.\n\n", who.c_str(), style == "first" ? "stop at the first failed test" : "run every test");
    std::printf("| Test | Input | Author's answer | Program printed | Result |\n|---:|---|---|---|---|\n");
    int firstBad = 0, passed = 0;
    for (size_t k = 0; k < tests.size(); k++) {
        std::string out = who == "good" ? solveGood(tests[k]) : who == "prompt" ? solvePrompt(tests[k]) : solveBorder(tests[k]);
        bool ok = tokens(out) == tokens(answers[k]);
        std::printf("| %zu%s | %s | %s | %s | %s |\n", k + 1, k == 0 ? " (sample)" : "", oneLine(tests[k]).c_str(),
                    oneLine(answers[k]).c_str(), oneLine(out).c_str(), ok ? "passed" : "**wrong**");
        if (ok) passed++;
        else if (!firstBad) firstBad = (int)k + 1;
        if (!ok && style == "first") break;                  // a Codeforces-style judge stops here
    }
    if (!firstBad) std::printf("\nVerdict: **Accepted** (%d of %zu tests passed).\n", passed, tests.size());
    else std::printf("\nVerdict: **Wrong answer on test %d**%s.\n", firstBad,
                     style == "all" ? (" (" + std::to_string(passed) + " of " + std::to_string(tests.size()) + " tests passed)").c_str() : "");
    return 0;
}
