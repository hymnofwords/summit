#include <algorithm>
#include <cassert>
#include <cctype>
#include <iostream>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>
using namespace std;

// [region stringbasics]
void inspectString(const string& s) {
    if (s.empty()) return;
    char first = s.front();
    char last = s.back();
    int n = (int)s.size();
    assert(first == s[0] && last == s[n - 1]);
}
// [endregion]

// [region readclean]
string readCleanLine(istream& in) {
    string line;
    if (!getline(in >> ws, line)) return "";
    if (!line.empty() && line.back() == '\r') line.pop_back();
    return line;
}
// [endregion]

// [region caesar]
char shiftLower(char c, int k) {
    int offset = ((c - 'a') + k) % 26;
    if (offset < 0) offset += 26;
    return (char)('a' + offset);
}
// [endregion]

// [region classify]
void countKinds(const string& s, int& digits, int& letters, int& spaces) {
    digits = letters = spaces = 0;
    for (char ch : s) {
        unsigned char uc = (unsigned char)ch;
        if (isdigit(uc)) digits++;
        else if (isalpha(uc)) letters++;
        else if (isspace(uc)) spaces++;
    }
}
// [endregion]

// [region tolower]
string toLowerAll(string s) {
    for (char& ch : s) ch = (char)tolower((unsigned char)ch);
    return s;
}
// [endregion]

// [region filteralpha]
string keepLetters(const string& s) {
    string out;
    out.reserve(s.size());
    for (char ch : s) {
        if (isalpha((unsigned char)ch)) out += ch;
    }
    return out;
}
// [endregion]

// [region findall]
vector<int> findAll(const string& text, const string& pat) {
    vector<int> hits;
    if (pat.empty()) return hits;
    size_t pos = text.find(pat, 0);
    while (pos != string::npos) {
        hits.push_back((int)pos);
        pos = text.find(pat, pos + 1);
    }
    return hits;
}
// [endregion]

// [region numcmp]
bool numericLess(const string& a, const string& b) {
    if (a.size() != b.size()) return a.size() < b.size();
    return a < b;
}
// [endregion]

// [region ispalin]
bool isPalindrome(const string& s) {
    int l = 0, r = (int)s.size() - 1;
    while (l < r) {
        if (s[l] != s[r]) return false;
        l++;
        r--;
    }
    return true;
}
// [endregion]

// [region revsub]
string reverseRange(string s, int l, int r) {
    reverse(s.begin() + l, s.begin() + r + 1);
    return s;
}
// [endregion]

// [region parseint]
bool parseIntStrict(const string& s, int& out) {
    stringstream ss(s);
    int v;
    char extra;
    if (!(ss >> v)) return false;
    if (ss >> extra) return false;
    out = v;
    return true;
}
// [endregion]

// [region adjequal]
int countAdjacentEqual(const string& s) {
    int n = (int)s.size();
    int cnt = 0;
    for (int i = 0; i + 1 < n; i++) {
        if (s[i] == s[i + 1]) cnt++;
    }
    return cnt;
}
// [endregion]

// [region trimk]
void dropLastK(string& s, int k) {
    if (k <= 0) return;
    if (k >= (int)s.size()) s.clear();
    else s.resize(s.size() - k);
}
// [endregion]

// [region splitcomma]
vector<string> splitDelim(const string& line, char delim) {
    vector<string> parts;
    stringstream ss(line);
    string tok;
    while (getline(ss, tok, delim)) parts.push_back(tok);
    return parts;
}
// [endregion]

// [region anagram]
bool areAnagrams(const string& a, const string& b) {
    if (a.size() != b.size()) return false;
    int freqA[26] = {}, freqB[26] = {};
    for (char c : a) if ('a' <= c && c <= 'z') freqA[c - 'a']++;
    for (char c : b) if ('a' <= c && c <= 'z') freqB[c - 'a']++;
    for (int i = 0; i < 26; i++) if (freqA[i] != freqB[i]) return false;
    return true;
}
// [endregion]

// [region strongpw]
bool isStrongPassword(const string& s) {
    if ((int)s.size() < 8) return false;
    bool hasUp = false, hasLo = false, hasDig = false;
    for (unsigned char uc : s) {
        if (isspace(uc)) return false;
        if (isupper(uc)) hasUp = true;
        else if (islower(uc)) hasLo = true;
        else if (isdigit(uc)) hasDig = true;
    }
    return hasUp && hasLo && hasDig;
}
// [endregion]

// [region joinwords]
string joinWith(const vector<string>& parts, const string& sep) {
    string out;
    size_t est = parts.size() * sep.size();
    for (const string& p : parts) est += p.size();
    out.reserve(est);
    for (int i = 0; i < (int)parts.size(); i++) {
        if (i > 0) out += sep;
        out += parts[i];
    }
    return out;
}
// [endregion]

// [region bigmod]
long long bigMod(const string& num, long long mod) {
    long long rem = 0;
    for (char c : num) rem = (rem * 10 + (c - '0')) % mod;
    return rem;
}
// [endregion]

// [region splitview]
vector<string_view> splitView(string_view sv, char delim) {
    vector<string_view> parts;
    size_t pos = 0;
    while (true) {
        size_t hit = sv.find(delim, pos);
        if (hit == string_view::npos) {
            parts.push_back(sv.substr(pos));
            break;
        }
        parts.push_back(sv.substr(pos, hit - pos));
        pos = hit + 1;
    }
    return parts;
}
// [endregion]

// [region viewslice]
bool startsWithIgnoreCase(string_view sv, string_view prefix) {
    if (sv.size() < prefix.size()) return false;
    for (size_t i = 0; i < prefix.size(); i++) {
        if (tolower((unsigned char)sv[i]) != tolower((unsigned char)prefix[i])) return false;
    }
    return true;
}
// [endregion]

int main() {
    inspectString("summit");
    istringstream iss("  hello world\r\n");
    assert(readCleanLine(iss) == "hello world");
    assert(shiftLower('z', 2) == 'b' && shiftLower('a', -1) == 'z');
    int d, l, sp; countKinds("ab 12!", d, l, sp);
    assert(d == 2 && l == 2 && sp == 1);
    assert(toLowerAll("AbC!") == "abc!");
    assert(keepLetters("a1b-2c") == "abc");
    assert(findAll("ababa", "aba") == (vector<int>{0, 2}));
    assert(numericLess("9", "10") && !numericLess("100", "20"));
    assert(isPalindrome("racecar") && !isPalindrome("hello"));
    assert(reverseRange("abcdef", 1, 4) == "aedcbf");
    int val = 0;
    assert(parseIntStrict("42", val) && val == 42 && !parseIntStrict("42x", val));
    assert(startsWithIgnoreCase("SummitPlan", "sum") && !startsWithIgnoreCase("Hi", "High"));
    assert(countAdjacentEqual("") == 0 && countAdjacentEqual("aabbba") == 3);
    string ts = "hello"; dropLastK(ts, 2); assert(ts == "hel"); dropLastK(ts, 10); assert(ts.empty());
    assert(splitDelim("a,b,c", ',') == (vector<string>{"a", "b", "c"}));
    assert(areAnagrams("listen", "silent") && !areAnagrams("cat", "car"));
    assert(isStrongPassword("Abc12345") && !isStrongPassword("abc 1234"));
    assert(joinWith({"red", "green", "blue"}, ", ") == "red, green, blue");
    assert(bigMod("123456789012345678901234567890", 9) == 0);
    auto vp = splitView("one,two,three", ',');
    assert(vp.size() == 3 && vp[1] == "two");
    cout << "LNG-11 snippets OK\n";
}
