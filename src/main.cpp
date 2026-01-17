#include <iostream>
#include <ostream>

#include "project.h"
#include "umm.h"
#include "umm.h"

int main() {
    int result = add(5, 3);
    std::cout << "Hello world" << std::endl;
    std::cout << "5 + 3 = " << result << std::endl;
    std::cout << "5 * 3 = " << mul(5, 3) << std::endl;
    std::cout << "5 - 3 = " << sub(5, 3) << std::endl;


    // heap
    // 0x1234123423452345 a {}
    //
    // stack
    // ----
    // 0xffffffff1234134 a 0x1234123423452345
    // ----


    Aclass* a = new Aclass();
    a->say();
    std::cout << "say called " << a->num_say_call << std::endl;
    Aclass& d = *a; // reference
    Aclass e = *a; // copy
    std::cout << "say called " << (*a).num_say_call << std::endl;
    std::cout << "say called " << d.num_say_call << std::endl;
    delete a;


    Aclass *c = NULL;
    {
        // Stack
        // ------
        // result 8
        // *a 0x1234123412341234
        // *c 0x2345243512341234
        // b {
        //   vtable
        //     say()
        //   num_say_call
        // }
        // ----
        //
        Aclass b;
        b.say();

        c = &b; // & is "address of"
        c->say();
    }
    // what is c? what happens if we use it?
    std::cout << "this is technically illegal:" << std::endl;
    std::cout << c->num_say_call << std::endl;
    c->say();
    std::cout << c->num_say_call << std::endl;

    std::cout << "end of program" << std::endl;
    return 0;
}
