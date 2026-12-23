#include <iostream>
#include <memory>
using namespace std;

int main() {
    cout << "| after this line | owners | int alive? |\n|---|---:|---|\n";
    weak_ptr<int> look;
    auto show = [&](const char* line) {
        cout << "| `" << line << "` | " << look.use_count() << " | " << (look.expired() ? "no" : "yes") << " |\n";
    };
    auto a = make_shared<int>(42);
    look = a;
    show("auto a = make_shared<int>(42);");
    auto b = a;
    show("auto b = a;");
    a.reset();
    show("a.reset();");
    b = nullptr;
    show("b = nullptr;");
}
