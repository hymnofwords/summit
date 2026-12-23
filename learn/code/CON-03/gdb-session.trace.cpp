// Runs gdb in batch mode on crashme.cpp and prints what it says. The program is compiled with -g -O0
// so that gdb can name functions, lines and variables.
#include <bits/stdc++.h>
using namespace std;

static string capture(const string& command) {
    string out;
    FILE* pipe = popen((command + " 2>&1").c_str(), "r");
    if (!pipe) return "(could not start)";
    char buf[512];
    while (fgets(buf, sizeof buf, pipe)) out += buf;
    pclose(pipe);
    return out;
}

// Keeps what a reader needs: drops thread notices and replaces machine-specific addresses.
static string tidy(const string& raw) {
    string out;
    istringstream in(raw);
    string line;
    while (getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.rfind("[New Thread", 0) == 0 || line.rfind("[Thread", 0) == 0 || line.rfind("[Inferior", 0) == 0) continue;
        if (line.empty()) continue;
        string cleaned;
        for (size_t i = 0; i < line.size(); ++i) {
            if (line[i] == '0' && i + 1 < line.size() && line[i + 1] == 'x') {
                size_t j = i + 2;
                while (j < line.size() && isxdigit((unsigned char)line[j])) ++j;
                cleaned += "0x...";
                i = j - 1;
            } else cleaned += line[i];
        }
        out += cleaned + "\n";
    }
    return out;
}

static void session(const string& title, const string& commands) {
    string dir = string(__FILE__).substr(0, string(__FILE__).find_last_of("/\\"));
    string tmp = (filesystem::temp_directory_path() / "summit-gdb-demo").string();
    filesystem::create_directories(tmp);
    filesystem::copy_file(dir + "/crashme.cpp", tmp + "/crashme.cpp", filesystem::copy_options::overwrite_existing);
    // Compiled from inside the folder, so gdb shows the bare file name.
    capture("cd /d \"" + tmp + "\" && g++ -std=c++20 -g -O0 crashme.cpp -o crashme.exe");
    string text = tidy(capture("cd /d \"" + tmp + "\" && gdb -batch -nx " + commands + " crashme.exe"));
    cout << "**" << title << "**\n\n```output\n" << text << "```\n\n";
}

int main() {
    session("Session 1: let it crash, then look around",
            "-ex run -ex bt -ex \"info locals\" -ex \"print found\" -ex up -ex \"print *a._M_impl._M_start@3\"");
    session("Session 2: stop at the start of the function and step",
            "-ex \"break firstEven\" -ex run -ex next -ex next -ex next -ex \"print x\" -ex \"print found\" -ex \"info breakpoints\"");
}
