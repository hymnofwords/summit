// demo: cannot overload by return type alone (compile error diagnostic)
int pick() { return 1; }
double pick() { return 1.5; }

int main() {
    return pick();
}
