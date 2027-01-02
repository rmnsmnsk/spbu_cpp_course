#include "number.hpp"
#include <iostream>

int main(){

    PositiveNumber a = PositiveNumber(26,1);
    PositiveNumber b = PositiveNumber(78,1);
    int c = a.NOD(b);
    std::cout << c << '\n';
    return 0;

}