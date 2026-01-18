#include <iostream>
#include <memory>
#include <ostream>

#include "project.h"
#include "umm.h"

int main() {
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

    std::cout << "end of program" << std::endl;
    return 0;
}
