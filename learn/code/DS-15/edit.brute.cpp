#include <algorithm>
#include <iostream>
#include <string>
int main() {
    std::string s;
    int q;
    std::cin >> s >> q;
    while (q--) {
        char c;
        int pos;
        std::cin >> c >> pos;
        if (c == 'I') {
            std::string w;
            std::cin >> w;
            s.insert(pos, w);
            continue;
        }
        int len;
        std::cin >> len;
        if (c == 'D') s.erase(pos, len);
        else if (c == 'R') std::reverse(s.begin() + pos, s.begin() + pos + len);
        else if (c == 'P') std::cout << s.substr(pos, len) << '\n';
        else {
            int to;
            std::cin >> to;
            std::string piece = s.substr(pos, len);
            s.erase(pos, len);
            s.insert(to, piece);
        }
    }
    std::cout << "=" << s << '\n';
}
