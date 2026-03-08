#include <iostream>
#include <vector>
#include <cassert>

int foldHelper(const std::vector<int>& v, int (*f)(int, int), size_t index) {
    if (index == v.size() - 1) {
        return v[index];
    }
    return f(v[index], foldHelper(v, f, index + 1));
}

int fold(const std::vector<int>& v, int (*f)(int, int)) {
    if (v.empty()) {
        std::cout << "Error: cannot fold an empty vector\n";
        return 0;
    }
    return foldHelper(v, f, 0);
}

int foldLeft(const std::vector<int>& v, int (*f)(int, int)) {
    if (v.empty()) {
        std::cout << "Error: cannot fold an empty vector\n";
        return 0;
    }
    int accumulator = v[0];
    for (size_t i = 1; i < v.size(); i++) {
        accumulator = f(accumulator, v[i]);
    }
    return accumulator;
}

int add(int a, int b)      { return a + b; }
int multiply(int a, int b) { return a * b; }
int subtract(int a, int b) { return a - b; }
int maxOf(int a, int b)    { return a > b ? a : b; }
int gcd(int a, int b)      { return b == 0 ? a : gcd(b, a % b); }

int main() {
    std::vector<int> v = {1, 2, 3, 4, 5};

    assert(fold(v, add)      == 15);
    assert(fold(v, multiply) == 120);
    assert(fold(v, subtract) == 3);
    assert(fold(v, maxOf)    == 5);

    assert(foldLeft(v, add)      == 15);
    assert(foldLeft(v, multiply) == 120);
    assert(foldLeft(v, subtract) == -13);

    assert(fold(v, gcd) == foldLeft(v, gcd));

    std::cout << "All assertions passed!\n";
    return 0;
}
