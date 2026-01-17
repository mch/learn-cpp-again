#include "umm.h"
#include <iostream>
#include <ostream>

int mul(int a, int b) {
    return a*b;
}

Aclass::Aclass() {
    std::cout << "Aclass constructor" << std::endl;
}

Aclass::Aclass(const Aclass& original) {
    std::cout << "Aclass copy constructor" << std::endl;
    //num_say_call = original.num_say_call;
}

Aclass::~Aclass() {
    std::cout << "Aclass destructor" << std::endl;
    num_say_call = -1;
}

void Aclass::say() {
    std::cout << "saying something" << std::endl;
    num_say_call++;
}
