#include <iostream>
#include "tipos.h"

int main() {
    Pos p{10, 30};
    Direcao d = Direcao::baixo;

    std::cout << "posicao: (" << p.x << ", " << p.y << ")" << std::endl;
    (void)d;
}
