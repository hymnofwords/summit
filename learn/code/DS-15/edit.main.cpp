#include <iostream>
#include "editor.hpp"
// start q, then: I pos s | D pos len | M pos len to | R pos len | P pos len
int main() {
    std::string start;
    int q;
    std::cin >> start >> q;
    Editor e;
    e.root = e.build(start);
    while (q--) {
        char c;
        int pos;
        std::cin >> c >> pos;
        if (c == 'I') {
            std::string s;
            std::cin >> s;
            e.insert(pos, s);
            continue;
        }
        int len;
        std::cin >> len;
        if (c == 'D') e.cut(pos, len);
        else if (c == 'R') e.reverse(pos, len);
        else if (c == 'P') std::cout << e.read(pos, len) << '\n';
        else {
            int to;
            std::cin >> to;
            int piece = e.cut(pos, len);
            e.paste(to, piece);
        }
    }
    std::cout << "=" << e.text() << '\n';
}
