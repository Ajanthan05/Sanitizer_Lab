// Calculator.h
#pragma once

class Calculator {
public:
    int add(int a, int b);
    static int multiply(int a, int b);

    static int count;

private:
    int speed;

public:
    void setSpeed(int s);
    int getSpeed();
};

template <typename T>
T addTempateFun(T a, T b) {
    return a + b;
}

// class template
template<typename T>
class Box {
    int value = 6;
public:
    T get() const;
};