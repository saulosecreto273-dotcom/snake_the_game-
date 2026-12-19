#pragma once

struct Pos {
    int x; // coluna
    int y; // linha
};
enum class Direcao {
    cima,
    baixo,
    esquerda,
    direita
};

constexpr int LARGURA = 30;
constexpr int ALTURA = 15;

