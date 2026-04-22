#include "src.hpp"
#include <iostream>
int main(){
    fraction<int> f;
    std::cout << f << "\n";
    f = 2; std::cout << f << "\n";
    f = {2,-6}; std::cout << f << "\n";
    f = fraction<int>{} - (f ^ -1ll); std::cout << f << "\n";
    f += f; std::cout << f << "\n";
    f *= f; std::cout << f << "\n";
    f ^= -1ll; std::cout << f << "\n";
    f -= f; std::cout << f << "\n";
    std::cout << static_cast<double>(f) << "\n";
    if(f) std::cout << "f is not zero\n"; else std::cout << "f is zero\n";
    try { f = f - (f ^ -114514ll); }
    catch (const std::exception &e) { std::cout << e.what() << "\n"; }
}
