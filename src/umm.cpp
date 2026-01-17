#include "umm.h"

#include <iostream>
#include <ostream>

int mul(int a, int b) { return a * b; }

Aclass::Aclass() { std::cout << "Aclass constructor" << std::endl; }

Aclass::Aclass(const Aclass& other) : num_say_call(other.num_say_call) {
    std::cout << "Aclass copy constructor" << std::endl;
}

Aclass::Aclass(const Aclass&& other) noexcept : num_say_call(other.num_say_call) {
    std::cout << "Aclass move constructor" << std::endl;
}

Aclass& Aclass::operator=(const Aclass& other) {
    std::cout << "Aclass copy assignment" << std::endl;
    num_say_call = other.num_say_call;
}

Aclass& Aclass::operator=(Aclass&& other) noexcept {
    std::cout << "Aclass move assignment" << std::endl;
    num_say_call = other.num_say_call;
}

Aclass::~Aclass() {
    std::cout << "Aclass destructor" << std::endl;
    num_say_call = -1;
}

void Aclass::say() {
    std::cout << "saying something" << std::endl;
    num_say_call++;
}
