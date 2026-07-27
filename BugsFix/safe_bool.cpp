#include <iostream>
#include <concepts>

template <typename T>
concept non_bool_integral = std::integral<T> && !std::same_as<bool, T>;

class safe_bool
{
    bool value = false;

public:
    constexpr safe_bool() = default;
    constexpr ~safe_bool() = default;

    // Allow only bool
    constexpr safe_bool(bool v) noexcept : value(v) {}

    constexpr safe_bool(const safe_bool&) = default;

    // Reject other types
    // constexpr safe_bool(non_bool_integral auto) = delete;
    template <typename T>
        requires non_bool_integral<T>
    constexpr safe_bool(T) = delete;

    constexpr safe_bool(float) = delete;
    constexpr safe_bool(char*) = delete;
};








int main() {
    safe_bool b = true;
}

/*
void setEnabled(bool enabled);
int main()
{
    setEnabled("false");
}

bool success = -100;  // ? True or False

bool b = 0.1;       // ? True or False

char* p = nullptr;
bool valid = p;

// Assignment Instead of Comparison
bool ready = false;
if (ready = true) {
    std::cout << "Running\n";
}

// Boolean Trap     ❓ What does true mean?
void SaveFile(bool overwrite);
SaveFile(true);

void connect(bool retry);
int main()
{
    connect(5);
}

// Implicit Pointer Conversion
Widget* widget = GetWidget();
void Draw(bool visible);

Draw(widget);

*/