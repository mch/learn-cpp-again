#pragma once
int mul(int a, int b);

class Aclass {
   public:
    Aclass();
    Aclass(const Aclass& /*original*/);
    ~Aclass();
    void say();

    // private:
    int num_say_call{};
};
