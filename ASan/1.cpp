#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

// Global buffer for global out-of-bounds demo
int g_numbers[8] = {0, 1, 2, 3, 4, 5, 6, 7};

struct Payload {
    int id;
    char tag[16];
};

static void banner(const char* name) {
    std::cout << "\n=============================\n";
    std::cout << "Running case: " << name << "\n";
    std::cout << "=============================\n";
}

static void fill_payload(Payload& p, int id, const char* t) {
    p.id = id;
    std::snprintf(p.tag, sizeof(p.tag), "%s", t);
}

static void consume(int x) {
    std::cout << "consume(" << x << ")\n";
}

// 1) Heap out-of-bounds access
static void heap_out_of_bounds() {
    banner("heap_out_of_bounds");

    const std::size_t n = 8;
    int* p = new int[n];

    for (std::size_t i = 0; i < n; ++i) {
        p[i] = static_cast<int>(i * 10);
    }

    // BUG: write one element past the end
    p[n] = 12345;

    // BUG: read one element past the end
    std::cout << "past-end value = " << p[n] << "\n";

    delete[] p;
}

// 2) Stack out-of-bounds access
static void stack_out_of_bounds() {
    banner("stack_out_of_bounds");

    int local[4] = {11, 22, 33, 44};

    for (int i = 0; i < 4; ++i) {
        std::cout << "local[" << i << "]=" << local[i] << "\n";
    }

    // BUG: write beyond stack array
    local[4] = 999;

    // BUG: read beyond stack array
    std::cout << "local[5]=" << local[5] << "\n";
}

// 3) Global out-of-bounds access
static void global_out_of_bounds() {
    banner("global_out_of_bounds");

    for (int i = 0; i < 8; ++i) {
        std::cout << "g_numbers[" << i << "]=" << g_numbers[i] << "\n";
    }

    // BUG: write beyond global array
    g_numbers[8] = 777;

    // BUG: read beyond global array
    std::cout << "g_numbers[9]=" << g_numbers[9] << "\n";
}

// 4) Use-after-free
static void use_after_free() {
    banner("use_after_free");

    Payload* p = new Payload{};
    fill_payload(*p, 42, "freed-object");

    std::cout << "before delete: " << p->id << " " << p->tag << "\n";

    delete p;

    // BUG: use-after-free
    std::cout << "after delete: " << p->id << " " << p->tag << "\n";
    p->id = 99;
}

// 5) Use-after-return
// This is the classic pattern that needs
// ASAN_OPTIONS=detect_stack_use_after_return=1
static int* return_stack_address() {
    int local_value = 1234;
    std::cout << "local_value address = " << &local_value << "\n";
    return &local_value; // BUG: returning address of local variable
}

static void use_after_return() {
    banner("use_after_return");

    int* p = return_stack_address();

    // BUG: dereference pointer to returned stack memory
    std::cout << "value via dangling stack pointer = " << *p << "\n";
    *p = 777;
}

// 6) Use-after-scope
// Compile with clang using:
// -fsanitize-address-use-after-scope
static void use_after_scope() {
    banner("use_after_scope");

    int* leaked_inner_ptr = nullptr;

    {
        int inner = 555;
        std::cout << "inner address = " << &inner << "\n";
        leaked_inner_ptr = &inner;
        std::cout << "inner value in scope = " << inner << "\n";
    } // inner is now out of scope

    // BUG: use-after-scope
    std::cout << "after scope value = " << *leaked_inner_ptr << "\n";
    *leaked_inner_ptr = 888;
}

// 7) Double-free
static void double_free() {
    banner("double_free");

    int* p = new int(321);
    std::cout << "allocated value = " << *p << "\n";

    delete p;

    // BUG: second delete on same pointer
    delete p;
}

// 8) Invalid free
static void invalid_free() {
    banner("invalid_free");

    int stack_local = 444;
    int* p = &stack_local;

    std::cout << "stack_local address = " << p << "\n";

    // BUG: freeing memory not allocated by new/malloc
    delete p;
}

// 9) Memory leak
static void memory_leak() {
    banner("memory_leak");

    // BUG: intentionally leaked heap object
    int* p1 = new int(101);
    std::cout << "leaking int at " << p1 << " value=" << *p1 << "\n";

    // BUG: intentionally leaked array
    char* p2 = new char[128];
    std::memset(p2, 'A', 127);
    p2[127] = '\0';
    std::cout << "leaking char buffer: " << p2 << "\n";

    // BUG: leak through smart pointer release
    auto up = std::make_unique<Payload>();
    fill_payload(*up, 7, "released-leak");
    std::cout << "releasing unique_ptr raw pointer = " << up.get() << "\n";
    (void)up.release(); // leaked on purpose

    // p1 and p2 are never freed
}

static void print_usage(const char* prog) {
    std::cout << "Usage: " << prog << " <case>\n";
    std::cout << "Cases:\n";
    std::cout << "  heap_oob\n";
    std::cout << "  stack_oob\n";
    std::cout << "  global_oob\n";
    std::cout << "  uaf\n";
    std::cout << "  uar\n";
    std::cout << "  uas\n";
    std::cout << "  double_free\n";
    std::cout << "  invalid_free\n";
    std::cout << "  leak\n";
}

int main(int argc, char** argv) {
    if (argc < 2) {
        print_usage(argv[0]);
        return 1;
    }

    std::string mode = argv[1];

    if (mode == "heap_oob") {
        heap_out_of_bounds();
    } else if (mode == "stack_oob") {
        stack_out_of_bounds();
    } else if (mode == "global_oob") {
        global_out_of_bounds();
    } else if (mode == "uaf") {
        use_after_free();
    } else if (mode == "uar") {
        use_after_return();
    } else if (mode == "uas") {
        use_after_scope();
    } else if (mode == "double_free") {
        double_free();
    } else if (mode == "invalid_free") {
        invalid_free();
    } else if (mode == "leak") {
        memory_leak();
    } else {
        print_usage(argv[0]);
        return 1;
    }

    std::cout << "Done.\n";
    return 0;
}

/*
:

clang++ -std=c++20 -g -O0 -Wall -Wextra -Werror -pedantic \
  -fsanitize=address -fsanitize-address-use-after-scope \
  -fno-omit-frame-pointer -fno-optimize-sibling-calls \
  sanitizer_bugs.cpp -o sanitizer_bugs

For use-after-return detection at runtime:

ASAN_OPTIONS=detect_stack_use_after_return=1 ./sanitizer_bugs uar

For leak detection:

ASAN_OPTIONS=detect_leaks=1 ./sanitizer_bugs leak
*/