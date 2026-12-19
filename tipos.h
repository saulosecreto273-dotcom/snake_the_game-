#pragma once

struct Tipo {
    int x; // coluna 
    int y; // linha
};
enum class direcao {
        cima,
        baixo,
        esquerda,
        direita
};

constexpr int largura = 30;
constexpr int altura = 15;

