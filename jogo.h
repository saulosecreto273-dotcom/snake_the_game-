#pragma once

#include <vector>
#include "tipos.h"

// Todo o estado do jogo fica aqui.
struct Jogo {
    std::vector<Pos> cobra;   // cobra[0] e a cabeca
    Pos comida;
    Direcao direcao;
    int pontos;
    bool fimDeJogo;
    bool venceu;
};

Jogo novoJogo();
void mudarDirecao(Jogo& jogo, Direcao nova);
void atualizar(Jogo& jogo);        // avanca um passo do jogo
int  esperaMs(const Jogo& jogo);   // quanto esperar entre os passos
