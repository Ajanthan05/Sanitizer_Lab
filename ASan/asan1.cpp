#include <iostream>
#include <vector>

using namespace std;

struct Node {
    int data = 0;
    Node* next = nullptr;
};

void T() {
    Node* n1 = new Node{1};
    n1->next = new Node{2};

    while(n1 != nullptr) {
        delete n1;
        n1 = n1->next;

        /*
        Node* next = n1->next;  // save before delete

        delete n1;

        n1 = next;  
        
Node{1}  This is an aggregate type.
It has:
    no user-defined constructor
    public members
    default member initializers
So C++ allows aggregate initialization

Equivalent: (C++20 designated initialization)
Node n{
    .data = 1
};

{} is preferred in modern C++.

Why?

Because it prevents narrowing conversions.

Example:

int x = 3.14;

Allowed:

x = 3

Data lost.
*/
    }
}

void DeReference_NULL_pte() {
    Node* n1 = new Node{1};
    n1->next = new Node{2};

    Node* iter = n1;
    while(iter != nullptr) {
        cout << iter->data << "\n";
        iter = iter->next;
    }
    cout << iter->data << "\n";
}

void Heap_Buffer_Overflow() {
    int* p = new int[4];

    p[0] = 10;
    p[1] = 20;
    p[2] = 30;
    p[3] = 40;

    p[4] = 50;   // BUG: one past the end

    delete[] p;
}

void Stack_buffer_overflow() {
    int values[4] = {10, 20, 30, 40};

    values[4] = 100;  // BUG
    std::cout << values[4] << '\n';
}

void Accessing_beyond_logical_size() {
    std::vector<int> v;
    v.reserve(10);

    // capacity = 10
    // size = 0

    int* p = v.data();

    p[0] = 42;       // BUG  NOT Detected
    std::cout << p[0] << '\n';
// The memory is allocated, but there is no int object at p[0] because size() == 0.
// This is a C++ object-lifetime/container correctness problem, and plain ASan may not report it.

    std::vector<int> v1{1, 2, 3};
    v1[5] = 100;      // BUG Normaly ditected
    // -D_GLIBCXX_DEBUG \ -D_GLIBCXX_DEBUG_PEDANTIC \ -D_GLIBCXX_ASSERTIONS // With this more info
    // You should get a libstdc++ diagnostic about an out-of-bounds container access.
}


int main() {
    // T();
    
    // Heap_Buffer_Overflow();
    Accessing_beyond_logical_size();
    
    return 0;
}
/*  
clang++-18 -Wall -Wextra -Werror -pedantic -g -O0 -fstandalone-debug -fsanitize=undefined UBsan.cpp 
*/