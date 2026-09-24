// b.cpp
#include <cstdio>

// But helper() has internal linkage because of: static
// That means helper() is private to this translation unit.
static void helper() {
    std::puts("foo from B");
}

void foo() {
    helper();
}

// means counter has internal linkage
static int counter = 0;

