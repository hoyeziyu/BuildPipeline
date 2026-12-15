#include <greeter/Greeter.h>

#include <iostream>

int main() {
    Greeter greeter;
    std::cout << greeter.greet() << '\n';
    std::cout << get_greeting() << '\n';
    return 0;
}
