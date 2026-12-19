#include <iostream>
#include "tipos.h"

int main() {
    Tipo p;
    p.x = 10;
    p.y = 30;
    direcao d = direcao::baixo;

    std::cout << "posicao: (  << p.x << p.y) " << std::endl;
}