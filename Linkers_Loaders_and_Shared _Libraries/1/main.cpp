// main.cpp
#include <iostream>

using namespace std;
void foo();

#include "Calculator.h"

void T_Static_Library() {
    Calculator c;

    int x = c.add(2, 3);
    [[maybe_unused]] int y = Calculator::multiply(4, 5); // static member function

    [[maybe_unused]] int z = c.multiply(2,3); // technically allowed syntax in some contexts,
                      // but it is still a static function
                      // A static member function has no object state through this.

// You have declared a static member, but traditionally you also need a definition
    //  static int count;
// in .cpp int Counter::count = 0;
// That definition creates storage for the variable.
     cout << "Static Member cariable: " << Calculator::count << "\n";

     c.setSpeed(5);
     cout << "Speed: " << c.getSpeed() << "\n";
/*
Calculator.h
     |
     | declaration
     v
main.cpp
     |
     | references Calculator::add()
     v
main.o
     |
     | linker resolves symbol
     v
libMath.a
     |
     v
Calculator.o
*/
    (void)x;
    // (void)y;
    // (void)z;
}

void templateFun() {
    auto x = addTempateFun<int>(10, 20);
    auto y = addTempateFun<double>(1.5, 2.5);
    (void)x;
    (void)y;
    Box<int> b;
    cout << "Class template: " << b.get() << "\n";
}

int main() {
    foo();

    T_Static_Library();
    templateFun();
}

/*
libB.a is an archive containing object files.

You can think of it like a box:

libB.a
+-----------------------+
| b.o                   |
| another.o             |
| math.o                |
| helper.o              |
+-----------------------+

For example:

ar rcs libB.a b.o c.o d.o

means:

libB.a
 ├── b.o
 ├── c.o
 └── d.o
 
ar rcs

contains options.

r — replace/add
r = replace existing member or add it

If b.o isn't already inside the archive, add it.

If it is already there, replace the old copy.

c — create

Create the archive if it doesn't already exist.

s — symbol index

Create/update an archive symbol index.

This makes linking against the static library more efficient and is important for normal linker use.

So:

ar rcs libB.a b.o

roughly means:

Create/update libB.a, put b.o inside it, and build the archive's symbol index. 

*/