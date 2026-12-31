#include "Serializer.hpp"
#include <iostream>

int main()
{
    Data data;
    data.id = 42;
    data.name = "Arthur";

    uintptr_t raw = Serializer::serialize(&data);
    Data* back = Serializer::deserialize(raw);

    std::cout << "original pointer: " << &data << std::endl;
    std::cout << "as a number:      " << raw << std::endl;
    std::cout << "pointer again:    " << back << std::endl;

    if (back == &data)
        std::cout << "OK: same pointer" << std::endl;
    else
        std::cout << "KO: different pointer" << std::endl;

    std::cout << "id: " << back->id << ", name: " << back->name << std::endl;
    return 0;
}