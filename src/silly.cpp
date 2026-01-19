#include <iostream>
#include <memory>
#include "silly.h"

void silly() {
    int const RESULT = add(5, 3);
    std::cout << "Hello world" << std::endl;
    std::cout << "5 + 3 = " << RESULT << std::endl;
    std::cout << "5 * 3 = " << mul(5, 3) << std::endl;
    std::cout << "5 - 3 = " << sub(5, 3) << std::endl;

    auto a = std::make_unique<Aclass>();
    a->say();
    std::cout << "say called " << a->num_say_call << std::endl;
    Aclass const& d = *a;  // reference
    Aclass const E = *a;   // copy
    std::cout << "say called " << (*a).num_say_call << std::endl;
    std::cout << "say called " << d.num_say_call << std::endl;

    Aclass* c = nullptr;
    {
        Aclass b;
        b.say();

        c = &b;  // & is "address of"
        c->say();
    }
    // what is c? what happens if we use it?
    // this should be a use after free, which valgrind (with no args) does not
    // find, but the sanitizers do.
    // std::cout << "this is technically illegal:" << std::endl;
    // std::cout << c->num_say_call << std::endl;
    // c->say();
    // std::cout << c->num_say_call << std::endl;


    // Do all strings have the same allocator?
    std::string greeting = "hello";
    auto allocator = greeting.get_allocator();
    std::cout << "String allocator max size: " << allocator.max_size() << std::endl;

    std::string curse = "drats";
    auto allocator2 = curse.get_allocator();
    std::cout << "Allocator: " << &allocator << ", " << & allocator2 << std::endl;
    if (&allocator == &allocator2) {
        std::cout << "Allocators are the same" << std::endl;
    } else {
        std::cout << "allocators are different" << std::endl;
    }

    std::cout << "end of program" << std::endl;
}

int add(int a, int b) { return a + b; }

int sub(int a, int b) { return a - b; }

int mul(int a, int b) { return a * b; }

Aclass::Aclass() { std::cout << "Aclass constructor" << std::endl; }

Aclass::Aclass(const Aclass& other) : num_say_call(other.num_say_call) {
    std::cout << "Aclass copy constructor" << std::endl;
}

Aclass::Aclass(const Aclass&& other) noexcept : num_say_call(other.num_say_call) {
    std::cout << "Aclass move constructor" << std::endl;
}

void Aclass::swap(Aclass& other) noexcept { std::swap(num_say_call, other.num_say_call); }

// copy and swap with move, using move constructor
Aclass& Aclass::operator=(Aclass other) {
    std::cout << "Aclass copy assignment" << std::endl;
    swap(other);
    num_say_call = other.num_say_call;
    return *this;
}

Aclass& Aclass::operator=(Aclass&& other) noexcept {
    std::cout << "Aclass move assignment" << std::endl;
    num_say_call = other.num_say_call;
    return *this;
}

Aclass::~Aclass() {
    std::cout << "Aclass destructor" << std::endl;
    num_say_call = -1;
}

void Aclass::say() {
    std::cout << "saying something" << std::endl;
    num_say_call++;
}
