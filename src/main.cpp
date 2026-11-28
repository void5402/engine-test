#include <iostream>
#include "objects.hpp"

int main(int,char**){
    std::cout << "Program started!\n";
    std::vector<Object> allobjects;
    allobjects.emplace_back(Object(0,0,0,10,10,10));

    return 0;
}