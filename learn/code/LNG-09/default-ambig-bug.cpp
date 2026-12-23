// demo: default argument collides with overload (compile error diagnostic)
int add(int a) { return a + 1; }
int add(int a, int b = 1) { return a + b; }

int main() {
    return add(5);
}
