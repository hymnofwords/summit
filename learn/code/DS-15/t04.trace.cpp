#include <cstdio>
#include "editor.hpp"
int main() {
    Editor e;
    e.root = e.build("stone");
    std::printf("| Command | Text afterwards | Length |\n|---|---|---:|\n");
    auto row = [&](const char* what) { std::printf("| %s | %s | %d |\n", what, e.text().c_str(), e.size()); };
    row("build stone");
    e.insert(0, "mile");
    row("insert mile at 0");
    int piece = e.cut(0, 4);
    row("cut 4 characters from 0");
    e.paste(e.size(), piece);
    row("paste them at the end");
    e.reverse(0, 5);
    row("reverse 5 characters from 0");
    e.cut(5, 2);
    row("delete 2 characters from 5");
}
