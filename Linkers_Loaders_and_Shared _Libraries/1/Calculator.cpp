#include "Calculator.h"

int Calculator::add(int a, int b) {
    return a+b;
}

int Calculator::multiply(int a, int b) {
    return a * b;
}

int Calculator::count = 10;
// That definition creates storage for the variable.

void Calculator::setSpeed(int s) {
    speed = s;
}

int Calculator::getSpeed() {
    return speed;
}

template <typename T>
T addTempletCPP(T a, T b) {
    return a + b;
}
// But then explicitly request which versions should be generated:
template int addTempletCPP<int>(int, int);
template double addTempletCPP<double>(double, double);
// Now the object file definitely contains the generated specialization.
// This is a common way of deliberately putting template implementations into a static library.

// class template
template<typename T>
T Box<T>::get() const {
    return value;
}
template int Box<int>::get() const;