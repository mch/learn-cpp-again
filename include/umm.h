#pragma once
int mul(int a, int b);

class Aclass {
   public:
    Aclass();
    Aclass(const Aclass& /*other*/);
    Aclass(const Aclass&& other) noexcept;
    Aclass& operator=(const Aclass& other);
    Aclass& operator=(Aclass&& other) noexcept;
    ~Aclass();
    void say();

    // private:
    int num_say_call{};
};
