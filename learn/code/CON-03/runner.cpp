// runner <program> <folder>: runs the program on every N.in in the folder and compares with N.out.
#include <bits/stdc++.h>
using namespace std;
namespace fs = std::filesystem;

// [region runner]
vector<string> tokens(const string& path) {
    ifstream in(path);
    vector<string> t;
    for (string w; in >> w;) t.push_back(w);
    return t;
}

int main(int argc, char** argv) {
    if (argc < 3) { cerr << "usage: runner <program> <folder>\n"; return 2; }
    string program = argv[1];
    fs::path folder = argv[2];
    vector<string> names;
    for (auto& e : fs::directory_iterator(folder))
        if (e.path().extension() == ".in") names.push_back(e.path().stem().string());
    sort(names.begin(), names.end(), [](const string& a, const string& b) {
        return a.size() != b.size() ? a.size() < b.size() : a < b;      // 2 before 10
    });
    fs::path got = fs::temp_directory_path() / "runner-got.txt";
    int passed = 0;
    for (const string& name : names) {
        string cmd = "\"\"" + program + "\" < \"" + (folder / (name + ".in")).string() + "\" > \"" + got.string() + "\"\"";
        auto start = chrono::steady_clock::now();
        int status = system(cmd.c_str());
        double ms = chrono::duration<double, milli>(chrono::steady_clock::now() - start).count();
        vector<string> want = tokens((folder / (name + ".out")).string()), have = tokens(got.string());
        string verdict = "PASS";
        if (status != 0) verdict = "CRASH (exit code " + to_string(status) + ")";
        else if (want != have) {
            size_t i = 0;
            while (i < want.size() && i < have.size() && want[i] == have[i]) ++i;
            verdict = "FAIL at token " + to_string(i + 1) + ": expected " + (i < want.size() ? want[i] : "(end)") +
                      ", got " + (i < have.size() ? have[i] : "(end)");
        }
        if (verdict == "PASS") ++passed;
        cout << "test " << name << ": " << verdict << (ms > 1000 ? "  (slow)" : "") << "\n";
    }
    cout << passed << " of " << names.size() << " passed\n";
    return passed == (int)names.size() ? 0 : 1;
}
// [endregion]
