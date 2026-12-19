#pragma once

#include <vector>
#include "tipos.h"

// Todo o estado do jogo fica aqui.
struct Jogo {
    std::vector<Tipo> cobra;   // cobra[0] e a cabeca
    Tipo comida;
    direcao direcao;
    int pontos;
    bool fimDeJogo;
    bool venceu;
};

Jogo novoJogo();
void mudarDirecao(Jogo& jogo, direcao nova);
void atualizar(Jogo& jogo);        // avanca um passo do jogo
int  esperaMs(const Jogo& jogo);   // quanto esperar entre os passos
