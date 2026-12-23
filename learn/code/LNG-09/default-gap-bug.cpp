// demo: default argument not at the rightmost end (compile error diagnostic)
int bad(int x = 1, int y) {
    return x + y;
}

int main() {
    return bad(2, 3);
}
